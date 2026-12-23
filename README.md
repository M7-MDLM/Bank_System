# Bank System

This is a C++ console banking application.

## Project layout

- `frontend/screens/` contains one class per screen (`.h` + `.cpp`), grouped by feature.
- `frontend/common/` contains the base screen class.
- `main.cpp` starts the main menu.
- `backend/` contains the client/person logic and client data.
- `shared/` contains utilities used by both layers.
- `docs/` contains project documentation and diagrams.
- `build/` contains compiled executables.

The terminal frontend currently calls the backend directly in-process. A separate GUI or web frontend will need a defined API or other integration layer.
