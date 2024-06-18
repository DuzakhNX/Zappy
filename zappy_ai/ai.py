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

    def check_incantation(self):
        required_resources = {
            1: {'linemate': 1},
            2: {'linemate': 1, 'deraumere': 1, 'sibur': 1},
            3: {'linemate': 2, 'sibur': 1, 'phiras': 2},
            4: {'linemate': 1, 'deraumere': 1, 'sibur': 2, 'phiras': 1},
            5: {'linemate': 1, 'deraumere': 2, 'sibur': 1, 'mendiane': 3},
            6: {'linemate': 1, 'deraumere': 2, 'sibur': 3, 'phiras': 1},
            7: {'linemate': 2, 'deraumere': 2, 'sibur': 2, 'mendiane': 2, 'phiras': 2, 'thystame': 1},
        }

        current_level = 1
        if all(self.inventory.get(resource, 0) >= amount for resource, amount in required_resources[current_level].items()):
            self.send_command('Broadcast incantation ready')
            response = self.send_command('Incantation')
            print(response)
        
    def handle_broadcast(self, message):
        if 'incantation ready' in message:
            self.send_command('Forward')if
    
    def move_to_cell(self, cell_index):
        if cell_index == 0:
            return

        moves = []
        if cell_index == 1:
            moves = ['Forward']
        elif cell_index in [2, 3]:
            moves = ['Forward'] * 2
        elif cell_index in [4, 5, 6, 7, 8]:
            moves = ['Forward'] * 3
            if cell_index == 4:
                moves.append('Left')
            elif cell_index == 5:
                moves.append('Forward')
            elif cell_index == 6:
                moves.append('Right')
            elif cell_index == 7:
                moves.extend(['Right', 'Forward'])
            elif cell_index == 8:
                moves.extend(['Right', 'Right'])

        for move in moves:
            self.send_command(move)
            time.sleep(0.1)

    def main_loop(self):
        while True:
            look_response = self.send_command('Look')
            vision = self.parse_look_response(look_response)
            inventory_response = self.send_command('Inventory')
            self.inventory = self.parse_inventory_response(inventory_response)

            self.decide_next_action(vision, self.inventory)

            broadcast_response = self.send_command('Listen')
            if broadcast_response:
                self.handle_broadcast(broadcast_response)

            time.sleep(0.1)

    def close(self):
        self.sock.close()