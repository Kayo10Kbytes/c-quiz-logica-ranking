# Quiz de Lógica com Ranking (C)

Quiz em C que carrega perguntas de um arquivo de texto e salva a pontuação em um ranking (CSV).

## Arquivos
- `data/perguntas.txt` — banco de perguntas (formato simples)
- `data/ranking.csv` — ranking gerado automaticamente
- `src/main.c` — código-fonte

## Formato do arquivo de perguntas
Cada questão deve seguir este padrão (com uma linha em branco ao final):

Pergunta  
Alternativa A  
Alternativa B  
Alternativa C  
Alternativa D  
Letra correta (A/B/C/D)

## Como compilar e executar

### Linux / macOS
```bash
gcc src/main.c -o app
./app
