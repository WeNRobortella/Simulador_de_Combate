Exercício realizado para a matéria de Programação do 2º Semestre do curso de Jogos Digitais da FATEC São Caetano do Sul. À seguir, as respostas das perguntas do exercício.

1. a) Criei uma função chamada "castCureMagic" que representa a habilidade de cura do jogador. Pode ser usada todo turno, mas para curar mais precisa de preparo.
b) Criei diversas habilidades que interagem entre si e atuam como debuffs. Por exemplo, tem a "castGreaseMagic" que interage com a "castFlamingWeaponMagic", onde uma atinge o inimigo com graxa e a outra acende a graxa com a espada em chamas.
c) Healer e debuffer são habilidades do personagem e não membros do grupo.

2. a) Adicionei estas variáveis em habilidades ou situações específicas. Para o jogador, a chance de erro só existe quando está afetado por cegueira, enquanto para o monstro, ele pode errar sua habilidade de investida, apenas.
b) Como colocado no item a), esta é uma habilidade que causa cegueira no jogador, diminuindo muito suas chances de acerto.

3. Criei uma variável de velocidade para o jogador e o monstro e também uma variável contadora. A variável de velocidade soma à contadora a cada ciclo do while e, quando a contadora chega em cem, o jogador ou o monstro tem seu turno e a contadora é reiniciada.