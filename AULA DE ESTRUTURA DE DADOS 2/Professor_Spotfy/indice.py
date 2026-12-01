import sys
import unicodedata
from collections import defaultdict

CAMPOS = ["ano", "duracao", "titulo", "artista", "genero", "idioma"]
CAMPOS_INDEXADOS = ["artista", "genero", "idioma"]


def normalizar(texto):
    # Deixa tudo em minusculo e remove os acentos
    texto = unicodedata.normalize("NFD", texto.strip().lower())
    return "".join(letra for letra in texto if unicodedata.category(letra) != "Mn")


def gerar_chaves(campo, valor):
    # Cria a chave de pesquisa do campo
    chave = normalizar(valor)
    chaves = {chave}

    # Se for genero, também separa as palavras para facilitar a busca
    if campo == "genero":
        chaves.update(chave.split())

    return chaves


def criar_indices(arquivo):
    # Cria os indices para artista, genero e idioma
    indices = {campo: defaultdict(list) for campo in CAMPOS_INDEXADOS}

    with open(arquivo, "rb") as arquivo_dados:
        arquivo_dados.readline()  # Pula o cabecalho

        while True:
            posicao = arquivo_dados.tell()
            linha = arquivo_dados.readline()

            if not linha:
                break

            linha = linha.decode("utf-8", errors="replace").strip()

            # Ignora linhas vazias ou que comecam com *
            if not linha or linha.startswith("*"):
                continue

            dados = linha.split("|")

            # Verifica se a quantidade de campos esta correta
            if len(dados) != len(CAMPOS):
                continue

            registro = dict(zip(CAMPOS, dados))

            # Adiciona a posicao do registro nos indices correspondentes
            for campo in CAMPOS_INDEXADOS:
                for chave in gerar_chaves(campo, registro[campo]):
                    indices[campo][chave].append(posicao)

    return indices


def pesquisar(arquivo, indices, campo, valor):
    # Recupera as posicoes dos registros encontrados
    posicoes = sorted(indices[campo].get(normalizar(valor), []))

    resultados = []

    with open(arquivo, "rb") as arquivo_dados:
        for posicao in posicoes:
            arquivo_dados.seek(posicao)

            linha = arquivo_dados.readline().decode(
                "utf-8", errors="replace"
            ).rstrip("\r\n")

            resultados.append(linha)

    return resultados


def main():
    # Verifica se os tres arquivos foram informados
    if len(sys.argv) != 4:
        print("Uso: python3 indice.py [arquivo de dados] [arquivo de entrada] [arquivo de saida]")
        sys.exit(1)

    arquivo_dados = sys.argv[1]
    arquivo_entrada = sys.argv[2]
    arquivo_saida = sys.argv[3]

    # Cria os indices antes de realizar as pesquisas
    indices = criar_indices(arquivo_dados)

    # Le as informacoes do arquivo de entrada
    with open(arquivo_entrada, "r", encoding="utf-8") as entrada:
        linhas = [linha.strip() for linha in entrada if linha.strip()]

    # Realiza as pesquisas e grava os resultados
    with open(arquivo_saida, "w", encoding="utf-8") as saida:

        # Cada pesquisa possui duas linhas: campo e valor
        for i in range(0, len(linhas) - 1, 2):
            campo = normalizar(linhas[i])
            valor = linhas[i + 1]

            # Verifica se o campo possui indice
            if campo not in indices:
                continue

            resultados = pesquisar(arquivo_dados, indices, campo, valor)

            for registro in resultados:
                saida.write(registro + "\n")


if __name__ == "__main__":
    main()

# Exemplo de execucao:
# python3 indice.py musicas.txt entrada02.txt saida02.txt
