import socket
from pynput.keyboard import Controller, Key

keyboard = Controller()

UDP_IP = "0.0.0.0"
UDP_PORT = 4210

# Mapeamento para Clone Hero
teclas = {
    "GREEN": "a",
    "RED": "s",
    "YELLOW": "j",
    "BLUE": "k",
    "ORANGE": "l",
    "STRUM": Key.up,
    "START": Key.down
}

pressionadas = set()

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind((UDP_IP, UDP_PORT))

print("Aguardando guitarra ESP32...")
print(f"Porta UDP: {UDP_PORT}")

while True:
    data, addr = sock.recvfrom(1024)
    mensagem = data.decode().strip()

    print(f"{addr} -> {mensagem}")

    try:
        botao, acao = mensagem.split(":")
    except:
        continue

    if botao not in teclas:
        continue

    tecla = teclas[botao]

    if acao == "DOWN":
        if botao not in pressionadas:
            keyboard.press(tecla)
            pressionadas.add(botao)

    elif acao == "UP":
        if botao in pressionadas:
            keyboard.release(tecla)
            pressionadas.remove(botao)
