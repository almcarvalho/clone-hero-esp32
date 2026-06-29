# Clone Hero ESP32 UDP

Projeto simples para usar uma guitarra feita com ESP32 no Clone Hero. O ESP32 le os botoes e envia comandos por UDP para este script Python, que aperta teclas no Windows.

OBS: ESSE PROJETO SÓ FUNCIONA COM UM CONTROLE, UM TECLADO, PARA MULTIPLAYER, VARIOS INSTRUMENTOS É NECESSÁRIO INSTALAR UM EMULADOR DE CONTROLE CHAMADO VIGEMBUS E USAR ESSE REPO:

https://github.com/almcarvalho/clone-hero-vigembus

Fizemos nele e deu tudo certo!

## O que precisa

- ESP32
- Arduino IDE
- Bibliotecas Arduino:
  - `WiFiManager`
  - `WiFi`
  - `WiFiUdp`
- Python 3.11 instalado no PC
- Clone Hero instalado

## Instalar dependencias do Python

Use o vscode pra facilitar sua vida:

<img width="1351" height="627" alt="image" src="https://github.com/user-attachments/assets/1b2e7fbb-a568-46c8-b581-7cf4876e6e0f" />


No terminal, dentro desta pasta:

```bash
pip install pynput
```

## Configurar o ESP32

1. Abra o codigo do ESP32 na Arduino IDE.
2. Instale a biblioteca `WiFiManager` pelo Library Manager.
3. Para mais estabilidade, envie direto para o IP do PC. Exemplo:

```cpp
IPAddress broadcastIP(10, 0, 0, 195);
```

Use `ipconfig` no terminal pra ver o ip de seu pc.

5. Grave o codigo no ESP32.
6. Após gravar o código no ESP32, abrirá um portal Wi-Fi, conecte no Wi-Fi `GUITARRA_CLONE_HERO` com a senha `12345678` e informe sua rede wi fi que ele vai usar, a mesma do pc, o pc pode tá ligado via cabo também, mas tem que ser no mesmo roteador.

## Rodar o receptor Python

Nesta pasta, execute:

```bash
python hero.py
```

Ele deve mostrar:

```text
Aguardando guitarra ESP32...
Porta UDP: 4210
```

Quando apertar botoes no ESP32, devem aparecer mensagens como:

```text
('10.0.0.xxx', 4210) -> GREEN:DOWN
```

## Mapeamento atual

```text
GREEN  -> A
RED    -> S
YELLOW -> J
BLUE   -> K
ORANGE -> L
STRUM  -> seta para cima
START  -> seta para baixo
```

Configure essas mesmas teclas dentro do Clone Hero.

## Se nao funcionar

- Confirme que o PC e o ESP32 estao na mesma rede Wi-Fi.
- Confirme que o IP no codigo do ESP32 e o IPv4 correto do PC.
- Libere o Python no Firewall do Windows.
- Confira se a porta e a mesma nos dois codigos: `4210`.
- Rode o `hero.py` antes de apertar os botoes.

# Guitar
<img width="4284" height="5712" alt="IMG_8249" src="https://github.com/user-attachments/assets/3eba2a2e-861f-479d-b83d-a136dde91e0e" />

