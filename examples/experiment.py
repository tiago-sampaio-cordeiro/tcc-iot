import asyncio
import aiocoap
import datetime
import sys

# Configurações do experimento
NUM_PACKETS = 100
SEND_INTERVAL = 5  # segundos
TIMEOUT = 4       # segundos para considerar pacote perdido

# Endereços dos servidores
SERVERS = [
    "fd00::202:2:2:2",
    "fd00::203:3:3:3",
    "fd00::204:4:4:4",
    "fd00::205:5:5:5",
    "fd00::206:6:6:6",
    "fd00::207:7:7:7",
    "fd00::208:8:8:8",
]

# SERVERS = [
#     "fd00::212:4b00:d77:8403",
#     "fd00::212:4b00:d6a:be83",
#     "fd00::212:4b00:d53:d407",
#     "fd00::212:4b00:d5d:eb84",
#     "fd00::212:4b00:d53:1b01",
#     "fd00::212:4b00:d6a:cb00",
#     "fd00::212:4b00:d77:6584",
# ]

RESOURCE = "/test/experiment"

# Contadores por servidor
stats = {s: {"sent": 0, "recv": 0, "lost": 0} for s in SERVERS}

def log(msg):
    ts = datetime.datetime.now().strftime("%H:%M:%S.%f")[:-3]
    print(f"[{ts}] {msg}", flush=True)

async def send_request(protocol, server, seq):
    uri = f"coap://[{server}]{RESOURCE}"
    request = aiocoap.Message(
        code=aiocoap.GET,
        uri=uri,
        mtype=aiocoap.CON
    )

    stats[server]["sent"] += 1
    log(f"PKT_SENT seq={seq} dst={server}")

    try:
        response = await asyncio.wait_for(
            protocol.request(request).response,
            timeout=TIMEOUT
        )
        stats[server]["recv"] += 1
        payload = response.payload.decode("utf-8")
        log(f"PKT_RECV seq={seq} src={server} payload=[{payload}]")

    except asyncio.TimeoutError:
        stats[server]["lost"] += 1
        log(f"PKT_LOST seq={seq} dst={server} (timeout)")

    except Exception as e:
        stats[server]["lost"] += 1
        log(f"PKT_LOST seq={seq} dst={server} (error: {e})")

async def run_experiment():
    log("=== INICIANDO EXPERIMENTO ===")
    log(f"Servidores: {len(SERVERS)}")
    log(f"Pacotes por servidor: {NUM_PACKETS}")
    log(f"Intervalo: {SEND_INTERVAL}s")
    log(f"Timeout: {TIMEOUT}s")
    log("")

    protocol = await aiocoap.Context.create_client_context()

    for seq in range(1, NUM_PACKETS + 1):
        tasks = [send_request(protocol, s, seq) for s in SERVERS]
        await asyncio.gather(*tasks)
        if seq < NUM_PACKETS:
            await asyncio.sleep(SEND_INTERVAL)

    await protocol.shutdown()

    # Resumo final
    log("")
    log("=== RESULTADO FINAL ===")
    total_sent = 0
    total_recv = 0
    total_lost = 0

    for server in SERVERS:
        s = stats[server]
        taxa = (s["lost"] * 100 // s["sent"]) if s["sent"] > 0 else 0
        log(f"Servidor {server}:")
        log(f"  Enviados: {s['sent']} | Recebidos: {s['recv']} | "
            f"Perdidos: {s['lost']} | Taxa: {taxa}%")
        total_sent += s["sent"]
        total_recv += s["recv"]
        total_lost += s["lost"]

    taxa_total = (total_lost * 100 // total_sent) if total_sent > 0 else 0
    log("")
    log(f"TOTAL:")
    log(f"  Enviados: {total_sent} | Recebidos: {total_recv} | "
        f"Perdidos: {total_lost} | Taxa: {taxa_total}%")

if __name__ == "__main__":
    asyncio.run(run_experiment())
