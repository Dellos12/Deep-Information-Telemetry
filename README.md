
# TelemetryField360: Integridade Estrutural & Deep Learning

Este projeto implementa um **Sistema de Telemetria Reativa** para campos de Deep Learning, ancorando modelos matemáticos do **MXNet** em uma estrutura espacial via **openFrameworks**.

## 🌀 O Conceito: Túnel de Integridade
O sistema utiliza a **Geometria da Informação** para mapear hiperplanos em variedades 3D observáveis. A telemetria atua como uma extensão determinística que protege a integridade do campo contra o colapso topológico (o "vácuo").

### Componentes Core:
- **Âncora (C++/oF):** Mantém o homeomorfismo implícito e a estabilidade espacial.
- **Campo (Python/MXNet):** Gera a métrica de Fisher e a reatividade 360°.
- **Terceira Onda:** Diálogo de energia via delay e reverberação para filtragem de latência.

## 🛠️ Execução
1. Gere o campo: `python src_python/exporte.py`
2. Assine o campo: `python src_python/integrity_check.py`
3. Inicie a Âncora: `make RunRelease` no diretório OF.
