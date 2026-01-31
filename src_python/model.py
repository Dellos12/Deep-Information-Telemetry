# %%
import mxnet as mx
from mxnet.gluon import nn
# %%
class InformationField(nn.Block):
    def __init__(self, **kwargs):
        super(InformationField, self).__init__(**kwargs)
        with self.name_scope():
            self.dense1 = nn.Dense(64, activation='tanh')
            self.dense2 = nn.Dense(32, activation='tanh') 
            self.output = nn.Dense(1, activation='sigmoid')

    def forward(self, x, y):
        eps = 1e-9
        # CORREÇÃO: MXNet utiliza Atan2 (A maiúsculo) para a função nativa
        # ou arctan(y/x) como fallback seguro para a geometria
        try:
            angle = mx.nd.Atan2(y, x + eps)
        except AttributeError:
            angle = mx.nd.arctan(y / (x + eps))
            
        radius = mx.nd.sqrt(x**2 + y**2 + eps)
        
        # Harmonização 360°
        features = mx.nd.concat(mx.nd.cos(angle), mx.nd.sin(angle), radius, dim=1)
        
        x = self.dense1(features)
        x = self.dense2(x)
        return self.output(x)