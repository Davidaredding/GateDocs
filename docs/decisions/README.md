# Engineering Decisions

This directory records meaningful design decisions, including context, alternatives, rationale, and revisit conditions. Early project assumptions should be labeled provisional rather than presented as final decisions.

## Current decision register

| ID | Decision | Status |
|---|---|---|
| ADR-001 | Use ESP32-C3 development boards for initial Phase 1 experiments | Provisional |
| ADR-002 | Use USB power for Phase 1; defer battery design to Phase 2 | Current approach |
| ADR-003 | Keep sensing/event detection independent from communications transport | Architectural principle |
| ADR-004 | Defer communications topology selection until sensing and power behavior are better understood | Open design constraint |
| ADR-005 | Establish small, cohesive Phase 1 firmware components with `main` as composition root | Accepted for initial implementation |
| ADR-006 | Defer the generalized Command Binding Framework until the minimum sensor path is working | Accepted direction; implementation deferred |

Individual ADR documents capture context, alternatives, consequences, and conditions for revisiting a decision.
