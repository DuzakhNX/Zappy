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