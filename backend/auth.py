"""
File to hold authorization functions.
Functions: hash_password() hashes a password using argon2.
"""


from argon2 import PasswordHasher
from argon2.exceptions import VerifyMismatchError, InvalidHashError


def hash_password(password):
    ph = PasswordHasher()
    return ph.hash(password) # hash


def verify_password(password, hash):
    """ Verifies a provided password against the stored hash
    @return True if the hash matches, False is an exception is raised """
    
    ph = PasswordHasher()
    try:
        ph.verify(hash, password)
    except VerifyMismatchError:
        print("Stored hash does not match the provided password.")
        return False
    except InvalidHashError:
        print("Invalid hash")
        return False
    return True