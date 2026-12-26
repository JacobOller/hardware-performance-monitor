from pathlib import Path
import json
import subprocess
import requests

# C++ client that prints the live readings.
REPO_ROOT = Path(__file__).resolve().parent.parent
EXE_PATH = REPO_ROOT / "build" / "Debug" / "final_project_jollerhe1.exe"

# Flask API that saves them.
API_BASE_URL = "http://localhost:5000"
LOG_USAGE_URL = f"{API_BASE_URL}/api/log-usage"
REQUEST_TIMEOUT_SECONDS = 5

# Device the readings are saved under.
USERNAME = "Alice_Dev"         # TODO: Make dynamic
DEVICE_NAME = "Alice-Desktop"  # TODO: Make dynamic


process = subprocess.Popen([str(EXE_PATH), "--live"],
    stdout=subprocess.PIPE, text=True)
assert process.stdout is not None  # Always set, because stdout=PIPE above.
try:
    for line in process.stdout:
        print(line.strip())
        reading = json.loads(line)
        response = requests.post(LOG_USAGE_URL,
            json={
                "username": USERNAME,
                "device_name": DEVICE_NAME,
                "usage": reading["usage"],
            },
            timeout=REQUEST_TIMEOUT_SECONDS
        )
        print(response.status_code, response.text)
finally:
    process.terminate()
