import socket
import threading

# Server configuration
HOST = '127.0.0.1'   # localhost (loopback address)
PORT = 3000         # port number (same as client)

def handle_client(conn, addr):
    """Handles communication with a connected client."""
    print(f"[+] Connected by {addr}")
    while True:
        data = conn.recv(1024)
        if not data:
            break
        conn.sendall(data)  # Echo back the received message
    conn.close()
    print(f"[-] Disconnected {addr}")

def main():
    """Starts the multithreaded echo server."""
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)  # allow quick restart
    server.bind((HOST, PORT))
    server.listen()
    print(f"[*] Server listening on {HOST}:{PORT}")
    
    try:
        while True:
            conn, addr = server.accept()
            # Each client handled by separate thread
            thread = threading.Thread(target=handle_client, args=(conn, addr))
            thread.start()
            print(f"[ACTIVE CONNECTIONS] {threading.active_count() - 1}")
    except KeyboardInterrupt:
        print("\n[!] Server shutting down...")
    finally:
        server.close()
        print("[*] Server stopped.")

if __name__ == "__main__":
    main()
