# px 0.4.2 for Windows x86-64

Built from `partnernetsoftware/cx-pkgs` commit `b5933bdd925127b09c6c4534b9d67fb75eaf28ea` with the public signed cx v0.5.129 compiler. This candidate targets Windows x86-64 only. The Windows ARM64 job was a build check, not a runtime test.

## Windows DNS compatibility

Earlier Windows builds lacked non-blocking TCP connect. This prevented DNS-over-TCP fallback from starting and affected two paths:

- `dns.mux-submit-tcp-async-registers-ev`: submitting an asynchronous TCP query must register its connection with the event loop.
- `dns.mux-async-tcp-timeout-failover-and-ev-clean`: a timed-out TCP query must fail over to another server and remove its event registrations.

Both exceptions were removed at the pinned commit. Its Windows x86-64 DNS suite passed without known exceptions in [run 49468264301](https://github.com/partnernetsoftware/cx-pkgs/actions/runs/49468264301). The full Windows suite ran 55 of 66 entries and skipped 11. This is source-suite evidence, not a claim that every test exercised the signed executable.
