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

    def connect(self):
        try:
            self.sock.connect((self.host, self.port))
            welcome_message = self.sock.recv(1024).decode().strip()
            print(f"Received: {welcome_message}")

            if welcome_message == "WELCOME":
                self.sock.sendall(f"{self.team_name}\n".encode())
                time.sleep(0.5)
                self.handle_server_messages()
            else:
                print("Failed to receive WELCOME message from server.")
        except Exception as e:
            print(f"An error occurred: {e}")
            self.close()

    def handle_server_messages(self):
        try:
            responses = []
            while len(responses) < 3:
                response = self.sock.recv(1024).decode().strip()
                if response:
                    responses.append(response)
                    print(f"Received: {response}")

            if len(responses) >= 3:
                client_num_response = responses[0]
                self.client_num = int(client_num_response)
                print(f"Client number: {self.client_num}")

                world_size_response = responses[1]
                world_size_parts = world_size_response.split()
                if len(world_size_parts) == 2:
                    self.world_size = (int(world_size_parts[0]), int(world_size_parts[1]))
                    print(f"World size: {self.world_size}")

                for response in responses:
                    if "dead" in response:
                        print("Received 'dead' message, disconnecting.")
                        self.close()
                        return
        except Exception as e:
            print(f"An error occurred while handling server messages: {e}")
            self.close()

    def send_command(self, command):
        try:
            self.sock.sendall(f"{command}\n".encode())
            time.sleep(0.1)
            return self.sock.recv(1024).decode()
        except Exception as e:
            print(f"An error occurred while sending command '{command}': {e}")
            self.close()

    def move_forward(self):
        return self.send_command('Forward')

    def turn_right(self):
        return self.send_command('Right')

    def turn_left(self):
        return self.send_command('Left')

    def look_around(self):
        return self.send_command('Look')

    def check_inventory(self):
        return self.send_command('Inventory')

    def broadcast_message(self, message):
        return self.send_command(f'Broadcast {message}')

    def connect_nbr(self):
        return self.send_command('Connect_nbr')

    def fork_player(self):
        return self.send_command('Fork')

    def eject_players(self):
        return self.send_command('Eject')

    def take_object(self, obj):
        return self.send_command(f'Take {obj}')

    def set_object_down(self, obj):
        return self.send_command(f'Set {obj}')

    def start_incantation(self):
        return self.send_command('Incantation')

    def collect_resource(self, resource, vision):
        for i, cell in enumerate(vision):
            if resource in cell:
                self.move_to_cell(i)
                self.take_object(resource)
                return
        self.move_forward()

    def parse_inventory_response(self, response):
        response = response.strip().lstrip('{').rstrip('}')
        inventory = {}
        for item in response.split(', '):
            key, value = item.split()
            inventory[key] = int(value)
        return inventory

    def parse_look_response(self, response):
        response = response.strip().lstrip('{').rstrip('}')
        return [cell.split() for cell in response.split(', ')]

    def decide_next_action(self, vision, inventory):
        needed_resources = {
            'linemate': 1,
            'deraumere': 1,
            'sibur': 2,
            'mendiane': 1,
            'phiras': 0,
            'thystame': 0,
        }

        for resource, amount in needed_resources.items():
            if inventory.get(resource, 0) < amount:
                self.collect_resource(resource, vision)
                return

        if inventory.get('food', 0) < 5:
            self.collect_resource('food', vision)
        else:
            self.check_incantation()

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
            self.broadcast_message('incantation ready')
            response = self.start_incantation()
            print(response)

     def handle_broadcast(self, message):
        if 'incantation ready' in message:
            self.move_forward()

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
            look_response = self.look_around()
            vision = self.parse_look_response(look_response)
            inventory_response = self.check_inventory()
            self.inventory = self.parse_inventory_response(inventory_response)

            self.decide_next_action(vision, self.inventory)

            broadcast_response = self.send_command('Listen')
            if broadcast_response:
                self.handle_broadcast(broadcast_response)

            time.sleep(0.1)

    def close(self):
        try:
            self.sock.close()
        except Exception as e:
            print(f"An error occurred while closing the socket: {e}")