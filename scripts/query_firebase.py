#!/usr/bin/env python3
"""Query Firebase Realtime Database to verify waterflow sensor data exists."""

import json
import os
import re
import sys
import requests

SECRETS_PATH = os.path.join(os.path.dirname(__file__), "..", "include", "secrets.h")
DB_PATH = "/sensors/waterflow"

def load_secrets():
    if not os.path.exists(SECRETS_PATH):
        print(f"Error: {SECRETS_PATH} not found")
        sys.exit(1)
    with open(SECRETS_PATH) as f:
        content = f.read()
    host = re.search(r'#define\s+FIREBASE_HOST\s+"([^"]+)"', content)
    auth = re.search(r'#define\s+FIREBASE_AUTH\s+"([^"]+)"', content)
    if not host or not auth:
        print("Error: FIREBASE_HOST or FIREBASE_AUTH not found in secrets.h")
        sys.exit(1)
    return host.group(1).strip("/"), auth.group(1)

def query_firebase():
    host, auth = load_secrets()
    if not host.startswith("https://"):
        host = f"https://{host}"
    url = f"{host}{DB_PATH}.json"
    params = {"auth": auth, "print": "pretty"}
    try:
        resp = requests.get(url, params=params, timeout=10)
        resp.raise_for_status()
    except requests.RequestException as e:
        print(f"Error: {e}")
        sys.exit(1)
    data = resp.json()
    if data is None:
        print("No data found at path:", DB_PATH)
        sys.exit(0)
    if isinstance(data, dict):
        entries = len(data)
        print(f"Found {entries} record(s) at {DB_PATH}:\n")
        for key, val in data.items():
            print(f"  ID: {key}")
            if isinstance(val, dict):
                for k, v in val.items():
                    print(f"    {k}: {v}")
            else:
                print(f"    {val}")
            print()
    else:
        print(f"Data at {DB_PATH}:\n{json.dumps(data, indent=2)}")

if __name__ == "__main__":
    query_firebase()
