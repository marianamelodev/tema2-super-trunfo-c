# Tema 2 — Super Trunfo em C (Consolidado: Novato + Aventureiro + Mestre)

Programa único com **menu** integrando os três níveis do PDF:
- **Novato**: cadastrar e exibir **duas cartas** (Estado, Código, Cidade, População, Área, PIB, Pontos Turísticos).
- **Aventureiro**: além do cadastro, **calcula e exibe** Densidade (população/área) e **PIB per capita** (PIB/população).
- **Mestre**: mantém o anterior, **calcula Super Poder** e **compara** atributo por atributo
  (regra especial: **Densidade — menor vence**; demais — **maior vence**), exibindo “Carta 1 venceu (1)” ou “Carta 2 venceu (0)”.

## Como compilar
```bash
gcc super_trunfo_consolidado.c -o super_trunfo
```

## Como executar
```bash
./super_trunfo
```
Menu:
```
1) Nível Novato
2) Nível Aventureiro
3) Nível Mestre
4) TODOS
0) Sair
```

## Observações
- O programa lê os dados **via teclado** em cada nível (duas cartas).
- Campos e regras seguem o PDF: densidade, PIB per capita e “Super Poder” (soma numéricos + inverso da densidade).

## Arquivos
```
tema2-super-trunfo-consolidado/
├─ super_trunfo_consolidado.c
└─ README.md
```
