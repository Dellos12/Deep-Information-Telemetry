
# %%

import hashlib
import os

# %%
def gerar_assinatura_campo(file_path):
    if not os.path.exists(file_path):
        print("❌ Erro: Binário não encontrado para assinatura.")
        return
    
    sha256_hash = hashlib.sha256()
    with open(file_path, "rb") as f:
        # Lê em blocos para suportar arquivos grandes (integridade de telecom)
        for byte_block in iter(lambda: f.read(4096), b""):
            sha256_hash.update(byte_block)
    
    assinatura = sha256_hash.hexdigest()
    
    # Salva a assinatura para conferência no Commit
    with open("export/checksum.txt", "w") as f:
        f.write(f"SHA256: {assinatura}\nTimestamp: {os.path.getmtime(file_path)}")
    
    print(f"🔐 Assinatura Industrial Gerada: {assinatura}")

if __name__ == "__main__":
    gerar_assinatura_campo("export/field_data.bin")