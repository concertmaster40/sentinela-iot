from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
import sqlite3
from datetime import datetime

app = FastAPI()

# O CORS é vital: ele permite que o Front-end (rodando em outra porta) acesse a API
app.add_middleware(
    CORSMiddleware, allow_origins=["*"], allow_methods=["*"], allow_headers=["*"]
)

class Leitura(BaseModel):
    mac_address: str
    temperatura: float
    umidade: float

def get_db():
    conn = sqlite3.connect("sentinela.db")
    conn.row_factory = sqlite3.Row
    cursor = conn.cursor()
    cursor.execute('''CREATE TABLE IF NOT EXISTS bancadas (mac_address TEXT PRIMARY KEY, nome_amigavel TEXT)''')
    cursor.execute('''CREATE TABLE IF NOT EXISTS leituras (id INTEGER PRIMARY KEY, mac TEXT, temp REAL, hum REAL)''')
    conn.commit()
    return conn

@app.post("/api/coleta")
async def receber(dados: Leitura):
    conn = get_db()
    conn.execute("INSERT OR IGNORE INTO bancadas (mac_address, nome_amigavel) VALUES (?, ?)", (dados.mac_address, f"Bancada {dados.mac_address[-5:]}"))
    conn.execute("INSERT INTO leituras (mac, temp, hum) VALUES (?, ?, ?)", (dados.mac_address, dados.temperatura, dados.umidade))
    conn.commit()
    return {"status": "ok"}

@app.get("/api/bancadas")
async def listar():
    conn = get_db()
    # Pega sempre a leitura mais recente de cada bancada
    cursor = conn.execute('''
        SELECT b.mac_address, b.nome_amigavel, l.temp, l.hum
        FROM bancadas b JOIN leituras l ON b.mac_address = l.mac
        WHERE l.id = (SELECT MAX(id) FROM leituras WHERE mac = b.mac_address)
    ''')
    return [dict(row) for row in cursor.fetchall()]
