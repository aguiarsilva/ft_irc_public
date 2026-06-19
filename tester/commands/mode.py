import socket
import time

def test_invite_only_mode(host, port, password):
    print("\n [COMMANDS][Mode][+i] Testing MODE +i (Invite-only channel)...\n")
    time.sleep(2)
    alice = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    bob = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

    try:
        # Connect Alice
        alice.connect((host, port))
        alice.send(f"PASS {password}\r\n".encode())
        alice.send(b"NICK alice\r\n")
        alice.send(b"USER alice 0 * :Alice\r\n")
        time.sleep(0.5)

        # Create and set +i
        alice.send(b"JOIN #secret\r\n")
        time.sleep(0.5)
        alice.send(b"MODE #secret +i\r\n")
        time.sleep(0.5)

        # Connect Bob
        bob.connect((host, port))
        bob.send(f"PASS {password}\r\n".encode())
        bob.send(b"NICK bob\r\n")
        bob.send(b"USER bob 0 * :Bob\r\n")
        time.sleep(0.5)

        # Bob tries to join invite-only channel
        bob.send(b"JOIN #secret\r\n")
        time.sleep(1)
        response = bob.recv(1024).decode()
        if "473" in response:
            print("\033[92m✅ PASSED\033[0m - User was denied as expected (473)")
        else:
            print(f"\033[91m❌ FAILED\033[0m - User could join unexpectedly or wrong response:\n↪ {response.strip()}")

        # Alice invites Bob
        alice.send(b"INVITE bob #secret\r\n")
        time.sleep(0.5)

        # Bob tries again
        bob.send(b"JOIN #secret\r\n")
        time.sleep(1)
        response = bob.recv(1024).decode()
        if "JOIN" in response or "#secret" in response:
            print("\033[92m✅ PASSED\033[0m - User was able to join after invitation")
        else:
            print(f"\033[91m❌ FAILED\033[0m - User couldn't join after invite:\n↪ {response.strip()}")

    except Exception as e:
        print(f"\033[91m❌ FAILED\033[0m - Error during test: {e}")
    finally:
        alice.close()
        bob.close()
