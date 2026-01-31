
# %%
import os
from mxnet import nd
import numpy as np
import time

# %%
def analisar_integridade_campo():
    base_path = "/home/devildev/TelemetryField360"
    bin_path = os.path.join(base_path, "export/field_data.bin")
    
    if not os.path.exists(bin_path):
        print("❌ Erro: O Túnel de Dados não foi encontrado. Execute o exporte.py primeiro.")
        return

    # Carrega a matriz 82x82x2 (Ativação + Reatividade)
    raw_data = np.fromfile(bin_path, dtype=np.float32)
    matrix = raw_data.reshape((82, 82, 2))
    
    ativacao = matrix[:, :, 0]
    reatividade = matrix[:, :, 1]

    # --- MÉTRICAS DE TELEMETRIA ---
    stress_global = np.mean(reatividade)
    pico_stress = np.max(reatividade)
    estabilidade_centro = np.mean(reatividade[35:45, 35:45]) # Analisa o núcleo do funil

    print(f"\n--- 🛰️ TELEMETRIA DE CAMPO: OBSERVAÇÃO DE RESPOSTA [{time.strftime('%H:%M:%S')}] ---")
    print(f"📊 Densidade da Malha: 82x82 (6724 pontos)")
    print(f"🌡️ Stress Médio: {stress_global:.6f}")
    print(f"⚡ Pico de Deformação: {pico_stress:.6f}")
    print(f"🌀 Estabilidade do Núcleo: {estabilidade_centro:.6f}")

    # --- LÓGICA DE DIAGNÓSTICO ---
    if stress_global < 0.5:
        status = "ESTÁVEL (Homeomorfismo Preservado)"
    elif stress_global < 1.5:
        status = "ALERTA (Vibração na Terceira Onda detectada)"
    else:
        status = "CRÍTICO (Risco de Desintegração para o Hiperplano)"

    print(f"🛡️ STATUS DE INTEGRIDADE: {status}")
    print("------------------------------------------------------------\n")

    # Verifica o "What is?" (Zonas de Silêncio)
    zonas_vazias = np.sum(ativacao < 0.01)
    if zonas_vazias > 500:
        print(f"⚠️ AVISO: Detectadas {zonas_vazias} zonas de vácuo informativo.")

if __name__ == "__main__":
    analisar_integridade_campo()