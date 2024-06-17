import socket
import time

class ZappyAI:
    def __init__(self, host, port, team_name):
        self.host = host
        self.port = port
        self.team_name = team_name
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.inventory = {}

    def connect(self):
        self.sock.connect((self.host, self.port))
        welcome_message = self.sock.recv(1024).decode().strip()
        print(f"Received: {welcome_message}")

        if welcome_message == "WELCOME":
            self.sock.sendall(f"{self.team_name}\n".encode())
            time.sleep(0.1) 
            self.handle_server_messages()
        else:
            print("Failed to receive WELCOME message from server.")

    def handle_server_messages(self):
    try:
        responses = []
        while len(responses) < 3:
            response = self.sock.recv(1024).decode().strip()
            responses.append(response)
            print(f"Received: {response}")

        client_num_response = responses[0]
        print(f"Client number: {client_num_response}")

        world_size_response = responses[1]
        print(f"World size: {world_size_response}")

        if "dead" in world_size_response:
            print("Received 'dead' message, disconnecting.")
            return
    except Exception as e:
        print(f"An error occurred while handling server messages: {e}")

    def send_command(self, command):
        self.sock.sendall(f"{command}\n".encode())
        return self.sock.recv(1024).decode()
    
    def collect_resource(self, resource, vision):
    for i, cell in enumerate(vision):
        if resource in cell:
            self.move_to_cell(i)
            self.send_command(f'Take {resource}')
            return
    self.send_command('Forward')

    def close(self):
        self.sock.close()