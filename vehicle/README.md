# vehicle — the hardware abstraction (milestone 5)

The single interface the driving code talks to: get a camera frame, set
steering and throttle (plus a timestamp and probably a "stop"/health signal).

Rules:
- Depends on nothing (not tml, not sim). Plain data types + one abstract class.
- Units are physical and documented (radians or normalized [-1, 1]? seconds
  or nanoseconds? RGB8 or float?). Decide once; both sim and real car convert to it.
- The simulator implements it first; a real RC car implements it later.
