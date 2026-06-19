import socket
import time
import sys
import threading

from commands.mode import test_invite_only_mode

RED = "\033[91m"
RESET = "\033[0m"

connected_count = 0
count_lock = threading.Lock()
test_results = []

disconnect_event = threading.Event()

def irc_test(host, port, password, nickname, channel="#testchannel"):
    irc = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    try:
        irc.connect((host, port))
    except Exception as e:
            print(f"[{nickname}] ❌ Failed to connect to {host}:{port} — {e}")
            return

    def send(command):
        print(f"[{nickname}] >>> {command.strip()}")
        irc.send((command + '\r\n').encode())
        time.sleep(0.3)

    def receive():
        try:
            response = irc.recv(4096).decode()
            if response.strip:
                print(f"[{nickname}] <<< {response.strip()}")
        except socket.timeout:
            pass

    # Loop until Enter is pressed
    while not disconnect_event.is_set():
        try:
            irc.settimeout(1.0)
            receive()
        except socket.timeout:
            continue
    irc.close()



def multiple_clients(host, port, password, num_clients=5):

    threads = []

    for i in range(num_clients):
        nick = f"user{i+1}"
        t = threading.Thread(target=irc_test, args=(host, port, password, nick))
        t.start()
        threads.append(t)
        time.sleep(0.1)

    connected_ok = False
    while True:
        answer = input(f"\n❓ Did new {num_clients} clients connected successfully? (y/n): ").strip().lower()

        if answer == "y" or answer == "yes":
            print(f"\n\033[92m✅ All {num_clients} clients were connected successfully.\033[0m")
            # test_results.append((num_clients, True))
            connected_ok = True
            break
        if answer == "n" or answer == "no":
            print("❌ It may not be possible to connect many clients to your IRC server.")
            # test_results.append((num_clients, False))
            break
        else:
            print("⚠️ Invalid input. Please enter 'y' or 'n'.")

    print("\n🛑 Disconnecting all clients...\n")
    disconnect_event.set()

    for t in threads:
        t.join()

    disconnected_ok = False
    while True:
        confirm = input(f"\n❓ Were all {num_clients} clients disconnected correctly? (y/n): ").strip().lower()

        if confirm in ("y", "yes"):
            print(f"\n\033[92m✅ All {num_clients} clients were disconnected successfully.\033[0m")
            disconnected_ok = True
            break
        elif confirm in ("n", "no"):
            print("\n❌ Some clients may not have disconnected properly.")
            break
        else:
            print("⚠️ Invalid input. Please enter 'y' or 'n'.")

    test_results.append((num_clients, connected_ok and disconnected_ok))


def test_multiple_clients_connections(host, port, password):
    while True:
        confirm = input("\n❓ Want to test a specific number of multiple clients? (y/n): ").strip().lower()

        if confirm in ("y", "yes"):
            while True:
                try:
                    new_num = int(input("🔢 Enter the number of clients to test: ").strip())
                    disconnect_event.clear()
                    multiple_clients(host, port, password, new_num)
                    break
                except ValueError:
                    print("⚠️ Please enter a valid number.")
        elif confirm in ("n", "no"):
            break
        else:
            print("⚠️ Invalid input. Please enter 'y' or 'n'.")

    

    print("\n📊 Multiple Clients Test:")
    for count, passed in test_results:
        status = "\033[92mPASSED\033[0m" if passed else "\033[91mFAILED\033[0m"
        print(f" • {count} clients → {status}")

def test_authentication(host, port, correct_password):
    test_cases = [
        ("Correct PASS", correct_password, "user1", "user1", True),
        ("Wrong PASS", "wrongpass", "user2", "user2", False),
        ("Missing PASS", None, "user3", "user3", False),
        ("Missing NICK", correct_password, None, "user4", False),
        ("Missing USER", correct_password, "user5", None, False),
    ]

    print("\n🔐 Testing authentication...\n")

    for description, password, nick, user, expected_success in test_cases:
        irc = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        try:
            irc.connect((host, port))
            print(f"🧪 Test: {description}")

            if password is not None:
                irc.send(f"PASS {password}\r\n".encode())

            if nick is not None:
                irc.send(f"NICK {nick}\r\n".encode())

            if user is not None:
                irc.send(f"USER {user} 0 * :Auth Test\r\n".encode())

            time.sleep(1)
            try:
                irc.settimeout(2)
                response = irc.recv(1024).decode()
                if expected_success and "Welcome" in response:
                    print(f"   \033[92m✅ PASSED\033[0m - {description}")
                elif not expected_success and "Password incorrect" in response or "Error" in response:
                    print(f"   \033[92m✅ PASSED (Rejected as expected)\033[0m - {description}")
                else:
                    print(f"   \033[91m❌ FAILED\033[0m - {description}\n       ↪ Response: {response.strip()}")
            except socket.timeout:
                if expected_success:
                    print(f"   \033[91m❌ FAILED\033[0m - No response (expected success)")
                else:
                    print(f"   \033[92m✅ PASSED (No response = rejected)\033[0m")

        except Exception as e:
            print(f"   \033[91m❌ FAILED\033[0m - Connection error: {e}")
        finally:
            irc.close()
        print()

import subprocess

# def test_invalid_port_handling():
#     print("\n🧪 Testing server startup with invalid port...")

#     # Try launching with an invalid port (66667)
#     try:
#         result = subprocess.run(
#             ["./ircserv", "66667", "mypass"],
#             capture_output=True,
#             text=True,
#             timeout=5
#         )

#         if result.returncode != 0 and "Invalid port" in result.stderr:
#             print("\033[92m✅ PASSED\033[0m - Invalid port correctly rejected.")
#         else:
#             print("\033[91m❌ FAILED\033[0m - Unexpected behavior.")
#             print("Stdout:", result.stdout)
#             print("Stderr:", result.stderr)
#     except Exception as e:
#         print(f"\033[91m❌ FAILED\033[0m - Crashed or timed out: {e}")

def is_server_running(host, port, timeout=2):
    try:
        with socket.create_connection((host, port), timeout):
            return True
    except (ConnectionRefusedError, socket.timeout, OSError):
        return False
    
if __name__ == "__main__":
    if (len(sys.argv) != 3):
        print("Usage: python3 ft_irc_tester.py <port> <password>")
        sys.exit(1)

    # host = sys.argv[1]
    port = int(sys.argv[1])
    password = sys.argv[2]
    # num_clients = int(sys.argv[4])   

    host = '127.0.0.1'

    if not is_server_running(host, port):
        print(f"\n{RED}❌ IRC server is not running on {host}:{port}. Start your IRC server before running the tests.{RESET}\n")
        sys.exit(1)
    # port = 6667
    # password = 'mypass'
    # test_invalid_port_handling()
    # test_multiple_clients_connections(host, port, password)
    # test_authentication(host, port, password)
    test_invite_only_mode(host, port, password)
