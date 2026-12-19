/* Built only by the native reference compiler, never by CX. */
#ifdef _WIN32
#define O1_EXPORT __declspec(dllexport)
#else
#define O1_EXPORT
#endif

typedef double (*Probe)(int, double, float, int, double, int, double);

O1_EXPORT double o1_host_callee(int a, double b, float c, int d,
                                double e, int f, double g) {
    if (a != -3 || b != 4.5 || c != -5.25f || d != 6 ||
        e != 7.5 || f != -8 || g != 9.25) return -1.0;
    return 18.25;
}

O1_EXPORT double o1_host_callback(Probe cb) {
    return cb(-13, 14.5, -15.25f, 16, 17.5, -18, 19.25);
}
