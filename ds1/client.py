import socket

# Client configuration
HOST = '127.0.0.1'   # must match server host
PORT = 3000       # must match server port

def main():
    """Connects to the server and sends messages interactively."""
    client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client.connect((HOST, PORT))

    print("Connected to server. Type 'exit' to quit.")
    while True:
        msg = input("> ")
        if msg.lower() == 'exit':
            break
        client.sendall(msg.encode())      # send message
        data = client.recv(1024)          # receive echo
        print("Echo:", data.decode())     # print response

    client.close()
    print("Disconnected from server.")

if __name__ == "__main__":
    main()
