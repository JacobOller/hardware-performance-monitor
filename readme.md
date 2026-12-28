# Hardware Performance Monitor

A Windows app that reads your PC's hardware info and shows it in a web UI. Live usage graphs are in progress.

- **C++ client** (`wmi/`): reads CPU, GPU, RAM and OS info, plus live CPU and RAM usage, through WMI
- **Flask API** (`backend/`): handles accounts and devices, stored in SQLite (`data/hardware_perf.db`)
- **React frontend** (`frontend/`): sign up, log in, and manage your devices

## Setup

Requires Windows, Python 3.10+, Node.js 20+, and Visual Studio with the C++ desktop workload (includes CMake). See `dependencies.txt` for details.

```powershell
pip install -r requirements.txt
cd frontend
npm install
```

## Running

**Backend** (http://localhost:5000):

```powershell
cd backend
python api.py
```

**Frontend** (http://localhost:5173), in a second terminal:

```powershell
cd frontend
npm run dev
```

**C++ client**, in VS Code with the CMake Tools extension:

- `F7`: build
- `Shift+F5`: build and run
- `Ctrl+F5`: build and debug, with breakpoints

Or run the built program from the project root:

```powershell
.\build\Debug\final_project_jollerhe1.exe          # print hardware info once
.\build\Debug\final_project_jollerhe1.exe --live   # print CPU/RAM usage every 2 seconds
```

To add your PC when you create an account, run the client without `--live` and paste its JSON line into the hardware box on the signup page.

## Roadmap

The goal is live usage graphs, using this pipeline:

```
C++ client (--live) -> Python collector -> Flask API -> SQLite -> React charts
```

- [x] Read hardware info and save it at signup
- [x] Hash passwords with argon2
- [x] Add `--live` mode to the C++ client
- [x] Output live readings as JSON
- [x] Add API routes to save usage data
- [x] Add API routes to read usage data
- [x] Write the Python collector
- [ ] Show live CPU and RAM graphs in the frontend with Recharts
    - [ ] Create frontend/src/pages/UsagePage.jsx
    - Add route in App.jsx
    - Add label to navlinks in Layout.jsx
    - Poll the API instead of using a "run button". A live graph needs `useEffect` with `setInterval`. 
    - Draw the chart (turn animations off)
    - Add inputs and states
- [ ] Average readings older than 24 hours to keep the database small

Later:

- [ ] Add login sessions to the API, which currently trusts the username it is sent
- [ ] Add an admin role that can view the whole database
- [ ] Collect GPU usage

## Credits

This started as a project for two university courses, CS2300 and CS2500. AI tools (Gemini and Claude) helped with parts of it, mainly the frontend and json formatting. Created by Jacob Ollerhead.

WMI references: [creating a WMI application in C++](https://learn.microsoft.com/en-us/windows/win32/wmisdk/creating-a-wmi-application-using-c-), [Win32 hardware classes](https://learn.microsoft.com/en-us/windows/win32/cimwin32prov/computer-system-hardware-classes)
