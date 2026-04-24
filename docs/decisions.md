# Registro de decisões

O enunciado deixa alguns pontos implícitos. Este documento captura cada
escolha feita para que revisores possam concordar ou contestar
explicitamente.

## D1 — O lixo começa vazio em cada rodada
O enunciado diz *"Quando o lixo estiver vazio (inicio de cada rodada) o
jogador pode jogar qualquer carta"*. Essa frase só faz sentido se o lixo
começar vazio — senão nunca estaria vazio no turno 1. Portanto, **não**
viramos uma carta inicial: o primeiro jogador pode descartar qualquer
carta da mão.

## D2 — Sete (G) faz o próximo jogador comprar 2 **e** perder a vez
O enunciado só diz *"compra 2 cartas"*. A regra tradicional do Mau-mau e
o paralelo com o Ás tornam natural que o punido também perca a vez.

## D3 — Nove (I) faz o jogador anterior comprar 3, mas **não** rouba a vez dele
O Nove pune alguém que não é o jogador atual. Fazer esse jogador
"perder a vez" não teria efeito prático, já que a vez dele não estava
chegando. Após a punição, o turno passa normalmente.

## D4 — Dama inverte o sentido e **depois** passa a vez
Depois de uma Dama, a flag de sentido é invertida e o cursor avança uma
casa no novo sentido. Observação: em uma partida de 2 jogadores, "o
próximo no sentido inverso" é o mesmo que "o próximo no sentido
original", então a Dama não tem efeito prático além de colocar a carta
no lixo — isso corresponde à leitura estrita do enunciado.

## D5 — Comprar carta inválida: guarda na mão e passa a vez
*"Se ainda não é possível ele passa a vez"*: a carta comprada vai para a
mão do jogador e o turno passa. Uma carta comprada que **é** válida é
jogada imediatamente, incluindo seu efeito especial.

## D6 — Inversão na reconstrução
O enunciado diz que o novo monte é *"o antigo lixo – topo, invertido"*.
Fazer `pop` no lixo já produz ordem do fundo para o topo, então basta
empurrar cada carta no monte — a semântica LIFO de `push/pop`
implementa a inversão para a gente.

## D7 — Desempate na eliminação
Se dois jogadores terminam a rodada com a mesma pontuação, o enunciado
é silencioso. Eliminamos o jogador de **menor id** para que a simulação
seja determinística. Qualquer regra determinística seria válida; esta
foi escolhida por ser a mais fácil de reproduzir no papel.

## D8 — "Mesmo valor ou mesmo número"
O enunciado diz *"mesmo valor ou mesmo número"*. Interpretamos como a
regra clássica do Mau-mau: **mesmo valor ou mesmo naipe**. Somente
assim o exemplo de descarte faz sentido.

## D9 — O exemplo do enunciado aceita qualquer vencedor
A saída de exemplo termina com `"Jogador 1ou2"`, mostrando que o
professor aceita qualquer das respostas para uma entrada simétrica. Com
nossas regras determinísticas, a saída em si também é determinística.

## D10 — As mesmas 104 cartas são reutilizadas entre rodadas da mesma partida
O enunciado fornece **104 cartas por partida**, enquanto uma partida
pode ter várias rodadas antes de um vencedor surgir. Cada rodada nova
reutiliza a mesma sequência de 104 cartas (é reposta no monte). As
mãos são esvaziadas entre rodadas.

## D11 — O primeiro jogador de cada nova rodada é o sobrevivente de menor id
O enunciado não diz quem abre uma nova rodada. Escolhemos o jogador de
menor id entre os sobreviventes — o equivalente a "a mesa não muda de
lugar, só tiramos quem foi eliminado".

## D12 — Travão contra deadlock em rodada travada
Adicionamos um contador `idle_turns` no laço da rodada. Se uma volta
completa acontecer sem ninguém jogar uma carta (monte vazio, lixo sem
possibilidade de rebuild, ninguém com carta legal), a rodada encerra
limpa e a eliminação normal por pontuação decide quem sai. Sem isso,
uma sequência patológica travaria o binário.
