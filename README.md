# Sentinela IoT 🛡️

> **Autonomous Environmental Auditing System for Ergonomics Compliance (NR-17)**

Sentinela IoT is a full-stack, distributed system designed to monitor thermal comfort in industrial assembly workstations. Built as a University Extension Project, it operates autonomously to ensure compliance with the Brazilian regulatory standard NR-17 (Ergonomics) and aligns with the UN's Sustainable Development Goal 3 (Good Health and Well-being).

---

## 🏗️ System Architecture (From Base to Top)

This project is built with a strict separation of concerns, ensuring high performance, scalability, and clean code.

### 1. The Base (Hardware & Edge)
* **Tech:** ESP32 + DHT11 Sensor + C++
* **Logic:** The microcontroller wakes up, connects to Wi-Fi, reads temperature/humidity, and sends a JSON payload to the central server.
* **Scalability:** It uses the hardware MAC Address as a universal UUID. You can add 100 new workstations just by plugging in new ESP32s with the exact same firmware—no hardcoded IDs required.

### 2. The Middle (Backend & Persistence)
* **Tech:** Python + FastAPI + SQLite
* **Logic:** Hosted on a Raspberry Pi, this layer acts as the brain. It receives asynchronous HTTP POST requests, validates the data strictly using Pydantic, and handles automated provisioning (Upserting new MAC addresses) into a lightweight SQLite database.

### 3. The Top (Frontend & Dashboard)
* **Tech:** React.js + Vite + CSS
* **Logic:** A Single Page Application (SPA) that consumes the FastAPI endpoints. It renders a real-time, responsive grid of workstation cards, instantly flagging any environment exceeding the 24°C comfort limit.

---

## 🚀 Raspberry Pi Setup & Deployment

The following instructions assume you are setting up the central server (Backend + Frontend) on a clean Raspberry Pi running a Debian-based Linux distribution.

### Prerequisites
Install the foundational system packages required for Python and Node.js:

sudo apt update
sudo apt install git python3-venv python3-pip nodejs npm

⚙️ 1. Backend Setup (FastAPI)

Navigate to the backend directory and set up the isolated Python environment to avoid system package conflicts (PEP 668).
Bash

cd backend

# Create the isolated sandbox
python3 -m venv sentinela-iot

# Activate the virtual environment
source sentinela-iot/bin/activate

# Install the API dependencies
pip install fastapi uvicorn pydantic sqlalchemy

To run the Backend on the local network:
Bash

uvicorn main:app --host 0.0.0.0 --port 8000

(The API will now listen on http://<RASPBERRY_PI_IP>:8000)

🎨 2. Frontend Setup (React/Vite)

Open a new terminal tab/window, navigate to the frontend directory, and install the Node modules.
Bash

cd frontend

# Download dependencies
npm install

To run the Frontend on the local network:
Bash

# The --host flag opens the Vite server to the local Wi-Fi
npm run dev -- --host

(The Dashboard will now be accessible via http://<RASPBERRY_PI_IP>:5173 on any PC or smartphone on the same network)

📡 Hardware Integration (ESP32)

  Open firmware/main.ino in the Arduino IDE.

  Ensure the DHT sensor library and ArduinoJson libraries are installed.

  Update the WIFI_SSID and WIFI_PASSWORD in your credentials file.

  Update the serverName variable with your Raspberry Pi's fixed local IP address (e.g., http://192.168.1.100:8000/api/coleta).

  Flash the code to the ESP32.
Developed for academic extension and occupational health innovation.
