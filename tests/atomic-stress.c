/* Run by atomic-stress-host.c. No callbacks into host code, global data or
 * OS imports from worker: the same body runs on every target and backend. */
#include "atomic-stress.h"

static void worker(struct Stress *s, int id) {
    if (id == HANDLER) {
        __atomic_signal_fence(__ATOMIC_SEQ_CST);
        __atomic_fetch_add(&s->sum, 1, __ATOMIC_RELAXED);
        __atomic_fetch_add(&s->hits, 1, __ATOMIC_RELEASE);
        return;
    }
    if (id == 0) {
        if (!__atomic_is_lock_free(4, &s->sum) || !__atomic_is_lock_free(4, &s->hits)) return;
        __atomic_store_n(&s->ready, 1, __ATOMIC_RELEASE);
        Word turns = 0;
        do {
            __atomic_fetch_add(&s->sum, 1, __ATOMIC_RELAXED);
            turns++;
        } while (__atomic_load_n(&s->hits, __ATOMIC_ACQUIRE) < SIGNALS);
        s->turns = turns;
        s->remaining = TOTAL;
        for (int i = 0; i < LITMUS; i++) {
            s->toggle[i] = 5;
            s->clear[i] = 255;
        }
    }

    /* Guaranteed failed strong CAS. The negative control drops its expected
     * writeback; both results go through the same host-side predicate. */
    Word expected = TOTAL + 1;
    if (__atomic_compare_exchange_n(&s->cas, &expected, 9, 0, 4, 2)) return;
    s->good[id] = expected;
    expected = TOTAL + 1;
    Word discarded = expected;
    if (__atomic_compare_exchange_n(&s->cas, &expected, 9, 0, 4, 2)) return;
    expected = discarded;
    s->broken[id] = expected;

    __atomic_fetch_add(&s->start, 1, 5);
    while (__atomic_load_n(&s->start, 2) != WORKERS) {}
    Word failures = 0;
    _Atomic Word *issued = &s->issued;
    for (int i = 0; i < ROUNDS; i++) {
        int slot = id * ROUNDS + i;
        Wide ticket = __atomic_fetch_add(&s->fetch, 1, __ATOMIC_SEQ_CST);
        if (ticket >= TOTAL) return;
        s->fetch_ticket[slot] = (Word)ticket;
        __sync_fetch_and_add(&s->byte, 1);
        __atomic_fetch_add(&s->half, 1, __ATOMIC_RELAXED);
        expected = __atomic_load_n(&s->cas, __ATOMIC_ACQUIRE);
        for (;;) {
            Word prior = expected;
            if (prior >= TOTAL) return;
            if (__atomic_compare_exchange_n(&s->cas, &expected, prior + 1, 0, 4, 2)) {
                if (expected != prior) return;
                s->cas_ticket[slot] = prior;
                break;
            }
            /* The counter never wraps or retreats. Retry with the actual
             * failed comparison's expected, not a fresh load. */
            if (expected <= prior || expected >= TOTAL) return;
            failures++;
        }

        /* Disjoint ticket slots, contended counters. Normalize both old
         * and new results to [0, TOTAL) without reloading the counter. */
        Word up;
        Wide down;
        if (id == 0) {
            up = (*issued)++;
            down = s->remaining-- - 1;
        } else if (id == 1) {
            up = ++*issued - 1;
            down = --s->remaining;
        } else {
            up = (s->issued += 1) - 1;
            down = (s->remaining -= 1);
        }
        if (up >= TOTAL || down >= TOTAL) return;
        s->up_ticket[slot] = up;
        s->down_ticket[slot] = (Word)down;
    }
    s->failures[id] = failures;

    /* Two-phase lost-update controls. Force all old values to be read
     * before publishing any. Serialize only the stale stores to avoid a
     * plain-write race. Split load/store has no locked/exclusive RMW. */
    Word stale = s->plain;
    Word unlocked = __atomic_load_n(&s->split, 0);
    s->stale[id] = stale;
    s->unlocked[id] = unlocked;
    __sync_fetch_and_add(&s->arrived, 1);
    while (__atomic_load_n(&s->arrived, 2) != WORKERS) {}
    while (__atomic_load_n(&s->turn, 2) != id) {}
    s->plain = stale + 1;
    __atomic_store_n(&s->split, unlocked + 1, 0);
    __atomic_store_n(&s->turn, id + 1, 3);

    /* Each participant changes its own bit in the same fresh words. */
    Word bit = 1u << id;
    for (int i = 0; i < LITMUS; i++) {
        s->set[i] |= bit;
        s->toggle[i] ^= bit;
        s->clear[i] &= ~bit;
    }

    /* Each slot is fresh, so publication and S store buffering need no
     * reset races. In particular both S loads cannot read the initial 0. */
    __atomic_fetch_add(&s->litmus, 1, 5);
    while (__atomic_load_n(&s->litmus, 2) != WORKERS) {}
    for (int i = 0; i < LITMUS; i++) {
        if (id == 0) {
            __atomic_store_n(&s->x[i], 1, 5);
            s->ry[i] = __atomic_load_n(&s->y[i], 5);
        } else if (id == 1) {
            __atomic_store_n(&s->y[i], 1, 5);
            s->rx[i] = __atomic_load_n(&s->x[i], 5);
        } else if (id == 2) {
            s->payload[i] = i + 1;
            __atomic_store_n(&s->published[i], 1, __ATOMIC_RELEASE);
        } else {
            while (!__atomic_load_n(&s->published[i], __ATOMIC_ACQUIRE)) {}
            s->received[i] = s->payload[i];
        }
    }
    /* Same forbidden outcome using only C11 implicit S stores and loads. */
    for (int i = 0; i < LITMUS; i++) {
        if (id == 0) {
            s->sx[i] = 1;
            s->sry[i] = s->sy[i];
        } else if (id == 1) {
            s->sy[i] = 1;
            s->srx[i] = s->sx[i];
        }
    }
    s->done[id] = 1;
}

int main(void) {
#ifdef STRESS_RAW_PE
    /* Raw PE has no stdio or portable function-address relocation. The
     * worker is its first function, immediately following __entry. */
    return 0;
#else
    const unsigned char *body = (const unsigned char *)worker;
#if defined(_WIN32) && defined(__x86_64__)
    /* On win/x86_64 the default backend's function address is the MS entry; the 8 bytes before it hold
     * CXMS and the offset of the body, which takes the CX register arguments stress_call supplies. */
    if (body[-8] == 'C' && body[-7] == 'X' && body[-6] == 'M' && body[-5] == 'S') body += *(const int *)(body - 4);
#endif
    Word key = fingerprint(body);
#ifdef _WIN32
    return (int)key;
#else
    printf("%d\n", (int)key);
    return 0;
#endif
#endif
}
