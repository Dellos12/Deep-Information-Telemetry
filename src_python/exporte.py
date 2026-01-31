# %%

import os
import mxnet as mx
from mxnet import nd, autograd
import numpy as np
from datetime import datetime
from model import InformationField

# %%
def fotografar_campo_reativo():
    base_path = "/home/devildev/TelemetryField360"
    net = InformationField()
    net.initialize(mx.init.Xavier())

    # Malha de Telemetria 82x82
    lin = nd.linspace(-1, 1, 82)
    grid_x = lin.expand_dims(0).broadcast_to((82, 82)).reshape((-1, 1))
    grid_y = lin.expand_dims(1).broadcast_to((82, 82)).reshape((-1, 1))
    grid_x.attach_grad()

    with autograd.record():
        f_x = net(grid_x, grid_y)
    
    # A reatividade física: como o campo responde a uma variação espacial
    f_x.backward()
    reatividade = nd.abs(grid_x.grad) # Tensão do campo em cada ponto

    # Exportação para o OF
    matrix = nd.stack(f_x.reshape((82, 82)), reatividade.reshape((82, 82)), axis=2)
    
    bin_path = os.path.join(base_path, "export/field_data.bin")
    with open(bin_path, "wb") as f:
        f.write(matrix.asnumpy().astype('float32').tobytes())
    
    print("🔭 Telemetria: Campo reativo capturado e exportado.")

if __name__ == "__main__":
    fotografar_campo_reativo()