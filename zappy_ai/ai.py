import socket
import time

class ZappyAI:
    def __init__(self, host, port, team_name):
        self.host = host
        self.port = port
        self.team_name = team_name
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.inventory = {}
        self.client_num = None
        self.world_size = (None, None)
        self.current_level = 1

    def connect(self):
        try:
            self.sock.connect((self.host, self.port))
            welcome_message = self.sock.recv(1024).decode().strip()
            print(f"Received: {welcome_message}")

            if welcome_message == "Welcome Player":
                self.sock.sendall(f"{self.team_name}\n".encode())
                time.sleep(0.5)
                self.handle_server_messages()
            else:
                print("Failed to receive Welcome Player message from server.")
        except Exception as e:
            print(f"An error occurred: {e}")
            self.close()