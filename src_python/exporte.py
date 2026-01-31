# %%

import os
import mxnet as mx
from mxnet import nd, autograd
import numpy as np
from datetime import datetime
from model import InformationField

# %%

def fotografar_campo_conhecimento():
    base_path = "/home/devildev/TelemetryField360"
    export_dir = os.path.join(base_path, "export")
    if not os.path.exists(export_dir): os.makedirs(export_dir)
    
    bin_path = os.path.join(export_dir, "field_data.bin")
    param_path = os.path.join(export_dir, "field_geometry.params")
    
    # Inicializa a Lei de Campo
    net = InformationField()
    net.initialize(mx.init.Xavier())
    
    grid_size = 82
    # Expandimos o domínio para [-2, 2] para localizar x=2 (x+3=5)
    lin = nd.linspace(-2, 2, grid_size) 
    grid_x = lin.expand_dims(0).broadcast_to((grid_size, grid_size))
    grid_y = lin.expand_dims(1).broadcast_to((grid_size, grid_size))
    
    x_flat = grid_x.reshape((-1, 1))
    y_flat = grid_y.reshape((-1, 1))
    x_flat.attach_grad()

    with autograd.record():
        # --- ÁREA 1: ÁLGEBRA (x + 3 = 5) ---
        # O campo busca estabilidade (zero) onde x = 2
        residual_algebra = nd.abs((x_flat + 3.0) - 5.0)
        
        # --- ÁREA 2: SINGULARIDADE (1 / 0) ---
        # Pressão infinita controlada no centro x=0
        singularidade = 1.0 / (nd.abs(x_flat) + 1e-7)
        
        # Ativação do Modelo
        output = net(x_flat, y_flat)
        
        # Fusão Determinística: O campo 'dobra' na álgebra e 'fura' no zero
        # Adicionamos 0.1 para evitar divisão por zero no residual
        campo_ativo = output * (1.0 / (residual_algebra + 0.1)) + (singularidade * 0.005)

    # --- TELEMETRIA: Captura da Reatividade ---
    campo_ativo.backward()
    
    # Métrica de Tensão do Campo
    reactivity = nd.sqrt(nd.square(x_flat.grad) + 1e-12)
    
    # CORREÇÃO INDUSTRIAL: Limpeza de NaN sem usar .isnan()
    # Em IEEE 754, NaN é o único valor que não é igual a si mesmo
    is_nan = (reactivity != reactivity)
    reactivity = nd.where(is_nan, nd.zeros_like(reactivity), reactivity)
    
    # Limitador de Integridade para o openFrameworks
    reactivity = nd.clip(reactivity, 0, 8)

    # Matriz 82x82x2 (Ativação e Reatividade)
    matrix = nd.stack(campo_ativo.reshape((grid_size, grid_size)), 
                      reactivity.reshape((grid_size, grid_size)), axis=2)
    
    # --- EXPORTAÇÃO ---
    nd.save(param_path, {'field_data': matrix})
    with open(bin_path, "wb") as f:
        f.write(matrix.asnumpy().astype('float32').tobytes())
        
    print(f"✅ Telemetria Estável: [x+3=5] e [Singularidade] mapeados.")
    print(f"📂 Arquivo gerado: {bin_path}")

if __name__ == "__main__":
    fotografar_campo_conhecimento()    