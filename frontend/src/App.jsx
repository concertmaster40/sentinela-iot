import { useState, useEffect } from 'react';
import './App.css'; // Puxa os estilos que fizemos no passo anterior

function App() {
  // 1. MEMÓRIA: Guarda a lista de bancadas que vem da API
  const [bancadas, setBancadas] = useState([]);

  // 2. AÇÃO: Função que bate no Python e atualiza a memória
  const buscarDados = () => {
    // Altere para o IP do PC que está rodando o Uvicorn
    fetch('http://10.16.0.15:8000/api/bancadas')
      .then(resposta => resposta.json())
      .then(dadosRecebidos => setBancadas(dadosRecebidos))
      .catch(erro => console.error("Falha ao buscar API:", erro));
  };

  // 3. GATILHO: Roda a função quando a tela abre, e depois a cada 10 segundos
  useEffect(() => {
    buscarDados();
    const timer = setInterval(buscarDados, 10000);
    return () => clearInterval(timer); // Limpa o timer se a tela fechar
  }, []);

  // 4. ESTRUTURA VISUAL (JSX): Transforma os dados em HTML
  return (
    <div className="container">
      <div className="header">
        <h1>Painel Sentinela IoT 🛡️</h1>
        <p>Monitoramento Ergonômico em Tempo Real (NR-17)</p>
      </div>
      
      <div className="grid">
        {/* Pega a lista na memória e 'mapeia' criando um Cartão para cada item */}
        {bancadas.map((b) => {
          // A regra de negócio que define o design
          const passouDoLimite = b.temp > 24;

          return (
            <div
              key={b.mac_address}
              // Usa template literals do JS para injetar a classe CSS correta dinamicamente
              className={`card ${passouDoLimite ? 'status-alerta' : 'status-ok'}`}
            >
              <h3>{b.nome_amigavel}</h3>
              <p className="mac">MAC: {b.mac_address}</p>
              
              <div className="dados">
                🌡️ {b.temp}°C | 💧 {b.hum}%
              </div>
              
              {/* Renderização condicional: Se passou do limite, mostra o alerta. Senão, mostra OK. */}
              {passouDoLimite ? (
                <p className="badge-alerta">⚠️ Calor acima da norma</p>
              ) : (
                <p className="badge-ok">✅ Temperatura adequada</p>
              )}
            </div>
          );
        })}
      </div>
    </div>
  );
}

export default App;
