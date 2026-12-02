"""
Replaces plain-text passwords in the User table with argon2 hashes.
Safe to re-run: passwords that are already argon2 hashes are skipped.
"""

import sqlite3
from pathlib import Path

from auth import hash_password

DB_PATH = Path(__file__).resolve().parent.parent / "data" / "hardware_perf.db"


def main():
    conn = sqlite3.connect(DB_PATH)
    curr = conn.cursor()

    rows = curr.execute("SELECT User_ID, Password FROM User").fetchall()
    updated = 0
    for user_id, password in rows:
        if password is None or password.startswith("$argon2"):
            continue
        curr.execute(
            "UPDATE User SET Password = ? WHERE User_ID = ?",
            (hash_password(password), user_id),
        )
        updated += 1

    conn.commit()
    conn.close()
    print(f"Hashed {updated} of {len(rows)} passwords.")


if __name__ == "__main__":
    main()
