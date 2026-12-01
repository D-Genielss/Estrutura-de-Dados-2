import sys
import unicodedata
from collections import defaultdict

CAMPOS = ["ano", "duracao", "titulo", "artista", "genero", "idioma"]
INDEXADOS = ["artista", "genero", "idioma"]


def normalizar(texto):
    """minúsculas + sem acento: 'Inglês' e 'ingles' viram a mesma chave"""
    texto = unicodedata.normalize("NFD", texto.strip().lower())
    return "".join(c for c in texto if unicodedata.category(c) != "Mn")


def chaves_do_campo(campo, valor):
    """Gênero é indexado pelo valor completo E por cada palavra
    ('pop rock' entra em 'pop rock', 'pop' e 'rock')."""
    chave = normalizar(valor)
    chaves = {chave}
    if campo == "genero":
        chaves.update(chave.split())
    return chaves


def construir_indices(arquivo):
    indices = {campo: defaultdict(list) for campo in INDEXADOS}
    with open(arquivo, "rb") as f:
        f.readline()                      # cabeçalho de controle
        while True:
            offset = f.tell()
            bruto = f.readline()
            if not bruto:
                break
            linha = bruto.decode("utf-8", errors="replace").strip()
            if not linha or linha.startswith("*"):
                continue
            partes = linha.split("|")
            if len(partes) != len(CAMPOS):
                continue
            reg = dict(zip(CAMPOS, partes))
            for campo in INDEXADOS:
                for chave in chaves_do_campo(campo, reg[campo]):
                    indices[campo][chave].append(offset)
    return indices


def buscar(arquivo, indices, campo, valor):
    offsets = sorted(indices[campo].get(normalizar(valor), []))  # ordem do arquivo
    resultados = []
    with open(arquivo, "rb") as f:
        for off in offsets:
            f.seek(off)
            linha = f.readline().decode("utf-8", errors="replace").rstrip("\r\n")
            resultados.append(linha)
    return resultados


def main():
    if len(sys.argv) != 4:
        print("Uso: python3 indice.py [arquivo de dados] [arquivo de entrada] [arquivo de saida]")
        sys.exit(1)

    arq_dados, arq_entrada, arq_saida = sys.argv[1], sys.argv[2], sys.argv[3]
    indices = construir_indices(arq_dados)

    with open(arq_entrada, "r", encoding="utf-8") as ent:
        linhas = [l.strip() for l in ent if l.strip()]

    with open(arq_saida, "w", encoding="utf-8") as sai:
        # lê de 2 em 2 linhas: campo, valor
        for i in range(0, len(linhas) - 1, 2):
            campo = normalizar(linhas[i])
            valor = linhas[i + 1]
            if campo not in indices:
                continue
            for registro in buscar(arq_dados, indices, campo, valor):
                sai.write(registro + "\n")


if __name__ == "__main__":
    main()

#python3 indice.py musicas.txt entrada02.txt saida02.txt