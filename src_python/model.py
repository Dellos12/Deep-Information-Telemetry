# %%
import mxnet as mx
from mxnet.gluon import nn
# %%

class InformationField(nn.Block):
    def __init__(self, **kwargs):
        super(InformationField, self).__init__(**kwargs)
        with self.name_scope():
            # A profundidade da rede define a "viscosidade" do campo
            self.dense = nn.Dense(32, activation='tanh') # Aumentado para maior resolução
            self.output = nn.Dense(1, activation='sigmoid')

    def forward(self, x, y):
        eps = 1e-9
        # Forma universal no MXNet para evitar AttributeError
        # Se mx.nd.atan2 falhar, usamos a lógica trigonométrica direta
        try:
            angle = mx.nd.atan2(y, x + eps)
        except AttributeError:
            angle = mx.nd.arctan(y / (x + eps))
            
        radius = mx.nd.sqrt(x**2 + y**2 + eps)
        features = mx.nd.concat(mx.nd.cos(angle), mx.nd.sin(angle), radius, dim=1)
        return self.output(self.dense(features))