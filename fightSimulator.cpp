// Inclusão de todas as bibliotecas que serão usadas no código
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <Windows.h>

// Instrução para evitar a repetição do namespace std no código
using namespace std;

// Definição de um tipo especial de variável para receber funções
typedef int(*func)(float (&)[13], float (&)[13], bool); // Definição de um tipo especial de atributo do tipo função para variáveis

// Função que calcula o dano causado por um ataque
void calculateDamage(float (&atk)[13], float (&def)[13]) {
    int dmgPwr = (atk[1] * def[4]);
    cout << dmgPwr << " de dano!";
    def[0] -= dmgPwr;
}

// Função da habilidade Curar
int castCureMagic(float (&pla)[13], float (&mon)[13], bool enb) {
    if (pla[0] < pla[6]) {
        int cureMagicFactor = 3,
        curePwr = pla[2] * cureMagicFactor,
        hpRes = 0;
        if (pla[0] > pla[6] - curePwr) {
            hpRes = curePwr - (pla[0] + curePwr - pla[6]);
        } else {
            hpRes = curePwr;
        }        
        if (enb) {
            cout << "Sua voz ecoa sua vontade. Uma luz recobre seu corpo e seus ferimentos são restaurados. Você recupera " 
            << hpRes << " pontos de vida!" << endl;
            pla[0] += hpRes;
        }
        return 0; 
    } else {
        cout << "Você não tem ferimentos para curar." << endl;
        return -1;
    }   
}

// Função da habilidade Arma Flamejante
int castFlamingWeaponMagic(float (&pla)[13], float (&mon)[13], bool enb) {
    int flamingWeaponMagicFactor = 2,
    buffPwr = pla[2] * flamingWeaponMagicFactor;
    if (enb) {
       cout << "Sua voz ecoa sua vontade. Da lâmina de sua espada nasce um fogo que queima em uma cor desconhecida!" << endl;
        pla[1] += buffPwr;
        return 30; 
    } else {
        cout << "O fogo arcano que banhava sua espada evanesce. As trevas e o frio que pareciam uma lembrança voltam espessos." << endl;
        pla[1] = pla[7];
        return 0;
    }
}

// Função da habilidade Graxa
int castGreaseMagic(float (&pla)[13], float (&mon)[13], bool enb) {
    int greaseMagicFactor = 2,
    drt = greaseMagicFactor * pla[2],
    accuracy = 20;
    if (pla[12] == 1) {
        accuracy = rand() % 20;
    }
    if (enb) {
        if (accuracy <= 14) {
            cout << "Sua voz ecoa sua vontade! Porém, você consegue ouvir a graxa caindo ao chão e evaporando." << endl;
            return -2;
        } else {
            cout << "Sua voz ecoa sua vontade! Você eleva sua mão e dela produz um jato de uma graxa negra viscosa que envolve o seu oponente!"
            << endl;
            mon[9] /= greaseMagicFactor;
			mon[3] = mon[9];
            return drt;
        }
    } else {
        cout << "A graxa evapora em poeira etérea e some no ar." << endl;
		if (mon[3] > 0) {
			mon[9] *= greaseMagicFactor;
			mon[3] = mon[9];
		}
		return -1;
    }
}

// Função da habilidade Graxa Flamejante
int castFlamingGreaseMagic(float (&pla)[13], float (&mon)[13], bool enb) {
    int flamingGreaseMagicFactor = 2,
    dmg = (flamingGreaseMagicFactor * pla[2]) * mon[4];
    if (enb) {
        cout << "O fogo se alimenta da carne do monstro causando " << dmg << " de dano!" << endl;
        mon[0] -= dmg;
        return 0;
    } else {
        cout << "A criatura urra e balança. Um vento frio que parece vindo das árvores apaga as chamas que a cobriam." << endl;
		mon[9] *= flamingGreaseMagicFactor;
		mon[3] = mon[9];
        return -2;
    }
}

// Função da habilidade Sopro Gélido
int castIcyBreathMagic(float (&pla)[13], float (&mon)[13], bool enb) {
    int icyBreathMagicFactor = 2,
    dmg = (icyBreathMagicFactor * pla[2]) * mon[4],
    drt = pla[2],
    accuracy = 20;
    if (pla[12] == 1) {
        accuracy = rand() % 20;
    }
    if (enb) {
        if (accuracy <= 14) {
            cout << "Sua voz ecoa sua vontade! Mas o sopro gélido é levado pelo vento sem atingir a criatura." << endl;
            return -2;
        } else {
            cout << "Sua voz ecoa sua vontade! O ar que sai de seus pulmões, carregado de magia, "
            << "se transforma em uma nuvem gélida que envolve a criatura por completo, congelando-a instantaneamente e"
            << " causando " << dmg << " de dano!" << endl;
            mon[0] -= dmg;
            mon[3] = 0;
            return drt;
        }
    } else {
        if (mon[4] != mon[10]) {
            cout << "Você sente um tremor e vê sombras saídas da floresta cercarem a criatura. O som de estilhaços revela a monstruosidade "
            << "mais uma vez, livre do gelo negro que a aprisionava!" << endl;
            mon[3] = mon[9];
            mon[4] = mon[10];
            return 0;
        } else {
            cout << "O gelo derrete e a criatura volta a se mover. Pingos de água escorrem de sua silhueta." << endl;
            mon[3] = mon[9];
            return 30;
        }        
    }    
}

// Função da habilidade Encharcado
int castSoftAndWetMagic(float (&pla)[13], float (&mon)[13], bool enb) {
    if (enb) {
        return 0;
    } else {
        cout << "A água que cobria o monstro seca..." << endl;
        return 0;
    }
}

// Função da habilidade Vapor Quente
int castHotVaporMagic(float (&pla)[13], float (&mon)[13], bool enb) {
    if (enb) { 
        return 0;
    } else {
        cout << "O vapor se dissipa em meio a escuridão." << endl;
        return 0;
    }
}

// Função da habilidade Relâmpago
int castLightningBoltMagic(float (&pla)[13], float (&mon)[13], bool enb) {
    int lightningBoltMagicFactor = 10,
    dmg = (lightningBoltMagicFactor * pla[2]) * mon[4],
    accuracy = 20;
    if (pla[12] == 1) {
        accuracy = rand() % 20;
    }
    if (enb) {
        if (accuracy <= 14) {
            cout << "Sua voz ecoa sua vontade! O relâmpago corta o ar com um grande trovejar, mas não encontra o monstro em seu caminho."
            << endl;
            return -2;
        } else {
            cout << "Sua voz ecoa sua vontade! Um formigamento percorre seu braço e se eleva, enquanto é possível ouvir um rugido "
            << "áspero e estridente que acompanha rajadas elétricas até seus dedos. Em uma explosão de luz e barulho ensurdecedor, "
            << "o relâmpago atinge a monstruosidade, causando " << dmg << " de dano!" << endl;
            mon[0] -= dmg;
            return 100;
        }
    } else {
        cout << "Você sente que sua energia arcana voltou ao pico!" << endl;
        return 0;
    }
}

// Função da habilidade do monstro Puxar Olhos
int conjureEyePull(float (&pla)[13], float (&mon)[13], bool enb) {
    int eyePullFactor = 1,
    drt = eyePullFactor * mon[2];
    if (enb) {
        // Condição que verifica se a habilidade já foi usada uma vez
        if (mon[12] == 0) {
           cout << "As mãos no fundo de seus olhos os puxam para algum lugar fora deste mundo. "
            << "Você encara um abismo e nele vê todas as vezes que já morreu. Quase levado à loucura, você se lembra de onde está. "
            << "Lutando contra as visões, você sente o mundo à sua volta, inalterado, e retorna ao combate, porém cego." << endl;
            mon[12] = 1;
        // Caso a habilidade já tenha sido usada uma vez, mostra o texto resumido
        } else {
            cout << "As mãos no fundo de seus olhos os puxam para algum lugar fora deste mundo. "
            << "Desta vez você está preparado!" << endl;
        }
        pla[12] = 1;
        return drt;
    } else {
        cout << "Em uma sensação agoniante, você sente seus olhos voltarem às órbitas e sua visão retornar. A monstruosidade parece ainda "
        << "mais horrível do que antes!" << endl;
        pla[12] = 0;
        return 0;
    }
}

// Função da habilidade do monstro Lâminas Sedentas
int conjureDrainingBlades(float (&pla)[13], float (&mon)[13], bool enb) {
    if (enb) {
        int drainingBladesFactor = 2,
        dmg = (drainingBladesFactor * mon[2]) - 20,
        dmgRand = (rand() % dmg + 20) * pla[4],
        curePwr = dmgRand * 3;
        cout << "Você sente lâminas cortando sua carne por baixo de suas vestes. A dor é excruciante! Porém, não há uma gota de sangue..."
        << "Você sofre " << dmgRand << " de dano!" << endl << "Parte dos ferimentos da criatura se regeneram! Ela recupera " << curePwr 
        << " pontos de vida!" << endl;
        pla[0] -= dmgRand;
        mon[0] += curePwr;
        return 0;
    } else {
        return 0;
    }
}

// Função que verifica se a habilidade já está ativa
bool checkSkillActive(func scb[10], func& xft) {
    if (xft != nullptr) {
        for (int i = 0; i < 10; i++) {
            if (scb[i] == xft
                || xft == castGreaseMagic && scb[i] == castFlamingGreaseMagic
                || xft == castIcyBreathMagic && scb[i] == castSoftAndWetMagic) {
                cout << "Você ainda precisa recuperar suas energias para usar esta habilidade novamente." << endl;
                if (xft == castLightningBoltMagic) {
                    cout << "O Relâmpago exige que você esteja com as energias no máximo." << endl;
                }
                xft = nullptr;        
                return false;                       
            } else if (xft == castGreaseMagic && scb[i] == castIcyBreathMagic) {
                cout << "A graxa não adere ao corpo congelado da criatura." << endl;
                xft = nullptr;
                return true;
            } else if (xft == castLightningBoltMagic && scb[i] == castSoftAndWetMagic) {
                return true;
            }
        }
    }
    return false;
}

// Função que gerencia a lista de habilidades ativas e desativa habilidades que chegam a zero
void manageTimers(int (&stms)[10], func (&sk)[10], bool (&psk)[10], float (&pla)[13], float (&mon)[13], bool& thGr) {
    for (int i = 0; i < 10; i++) {
        if (stms[i] > 0) {
            if (psk[i] && stms[i] % 10 == 0) {
                sk[i](pla, mon, true);
            }
            stms[i]--;
            if (stms[i] <= 0) {              
                stms[i] = sk[i](pla, mon, false);
                if (stms[i] > 0) {
                    sk[i] = castSoftAndWetMagic;
                } else if (stms[i] < 0){
                    if (stms[i] == -2) {
                        cout << "Junto das chamas, a graxa densa também se extingue." << endl;
                    }
					mon[9] *= 2;
                    thGr = false;
                    stms[i] = 0;
                    sk[i] = nullptr;
                } else {
                    sk[i] = nullptr;
                }                
                if (psk[i]) {
                    psk[i] = false;
                }
            }
        }
    }
}

// Função que verifica se uma habilidade com temporizador foi ativada e registra na lista
void writeTimers(int stm, int (&stms)[10], func (&sk)[10], func xft, bool penb, bool (&psk)[10]) {
    if (stm > 0) {
        for (int i = 0; i < 10; i++) {
            if (stms[i] == 0) {
                stms[i] = stm;
                sk[i] = xft;
                if (penb) {
                    psk[i] = true;
                } else {
                    psk[i] = false;
                }
                break;
            }
        }
    }
}

void checkInteraction(float (&pla)[13], float (&mon)[13], func (&skc)[10], int& stm, int (&stms)[10], bool (&psk)[10], func& xft, bool& penb, int opt, bool& thGr) {
    switch(opt) {
        case 1:
            for (int i = 0; i < 10; i++) {
                // Interações da magia Arma Flamejante
                if (skc[i] == castFlamingWeaponMagic) {
                    for (int j = 0; j < 10; j++) {
                        // Interação com a magia Graxa
                        if (skc[j] == castGreaseMagic) {
                                cout << "As chamas de sua espada acendem a graxa que queima a monstruosidade e revela sua face distorcida!" << endl;
                                mon[3] *= 2;
                                if (mon[3] != mon[9]) {
                                    cout << "A graxa, mais espessa, ainda impede o movimento do monstro!" << endl;
                                }
                                skc[j] = nullptr;
                                xft = castFlamingGreaseMagic;
                                stms[j] = 0;
                                stm = 3 * pla[2];
                                penb = true;
                        }
                        // Interação com a magia Sopro Gélido
                        if (skc[j] == castIcyBreathMagic) {
                            cout << "O calor da espada derrete um pouco do gelo!" << endl;
                            stms[j] -= 10;
                            if (stms[j] <= 0) {
                                stms[j] = 1;
                            }
                        }
                        // Interação com a magia Encharcado
                        if (skc[j] == castSoftAndWetMagic) {
                            cout << "A água que escorria do monstro evapora, criando uma nuvem de vapor em seu entorno!" << endl;
                            skc[j] = castHotVaporMagic;
                            stms[j] = 30;
                        }
                    }
                }
            }
        break;

        case 2:
            // Interações da magia Sopro Gélido
            if (xft == castIcyBreathMagic) {
                for (int i = 0; i < 10; i++) {
                    // Interação com a magia Graxa Flamejante
                    if (skc[i] == castFlamingGreaseMagic) {
                        int dmg = 50 * mon[4];
                        cout << "As chamas que cobriam a criatura são apagadas." << endl;
                        cout << "O choque entre calor e frio extremos causa " << dmg << " de dano!" << endl;
                        mon[0] -= dmg;
                        skc[i] = nullptr;
                        stms[i] = 0;
                    }                    
                }
                for (int i = 0; i < 10; i++) {
                    // Interação com a magia Vapor Quente
                    if (skc[i] == castHotVaporMagic) {
                        if (thGr) {
                            cout << "O vapor em torno da criatura ressublima e congela a graxa densa! O gelo negro parece intransponível!"
                            << endl;
							mon[9] *= 2;
                            thGr = false;
                            mon[4] /= 2;
                            stm *= 4;
                        } else {
                            cout << "O vapor em torno da criatura ressublima. O gelo é mais espesso!" << endl;
                            stm *= 2;
                        }          
                        skc[i] = nullptr;
                        stms[i] = 0;              
                    }
                }
            }            
            // Interações da magia Relâmpago
            if (xft == castLightningBoltMagic) {
                 for (int i = 0; i < 10; i++) {
                    // Interação com a magia Encharcado
                    if (skc[i] == castSoftAndWetMagic) {
                        int lightningBoltMagicFactor = 10,
                        dmg = ((lightningBoltMagicFactor * pla[2]) * 2) * mon[4],
                        accuracy = 20;
                        if (pla[12] == 1) {
                            accuracy = rand() % 20;
                        }
                        if (accuracy <= 14) {
                            cout << "Sua voz ecoa sua vontade! O relâmpago corta o ar com um grande trovejar, mas não encontra o monstro em seu caminho."
                            << endl;
                            stm = 0;
                        } else {
                            cout << "Sua voz ecoa sua vontade! Um formigamento percorre seu braço e se eleva, enquanto é possível ouvir um rugido "
                            << "áspero e estridente que acompanha rajadas elétricas até seus dedos. Em uma explosão de luz e barulho ensurdecedor, "
                            << "o relâmpago atinge a monstruosidade encharcada, causando " << dmg << " de dano! Acerto crítico!" << endl;
                            mon[0] -= dmg;
                            stm = 100;
                            for (int j = 0; j < 10; j++) {
                                // Interação com a magia Graxa
                                if (skc[j] == castGreaseMagic) {
                                    int greaseMagicFactor = 2,
                                    drt = greaseMagicFactor * pla[2];
                                    cout << "A graxa parece reagir e ficar mais densa!" << endl;
                                    thGr = true;
                                    mon[3] /= 2;
                                    stms[j] = drt;                                    
                                }
                            }
                        }
                    }
                }
            }
        break;
    }        
}

// Função que abre a lista de habilidades do jogador
func abilitiesList(bool& playerChoiceLoop) {
    char skillChoice;
    bool skillChoiceLoop = true;
    while(skillChoiceLoop) {
        skillChoiceLoop = false;
        cout << "C - Curar;" << endl 
        << "F - Arma Flamejante;" << endl 
        << "G - Graxa;" << endl
        << "S - Sopro Gélido;" << endl 
        << "R - Relâmpago;" << endl
        << "V - Voltar;" << endl
        << "Comando: ";
        cin >> skillChoice;
        switch(skillChoice) {
            case 'C':
            case 'c':
                return castCureMagic;
            break;

            case 'F':
            case 'f':
                return castFlamingWeaponMagic;
            break;

            case 'G':
            case 'g':
                return castGreaseMagic;
            break;

            case 'S':
            case 's':
                return castIcyBreathMagic;
            break;

            case 'R':
            case 'r':
                return castLightningBoltMagic;
            break;

            case 'V':
            case 'v':
                playerChoiceLoop = true;
                return nullptr;
            break;

            default:
                cout << "Comando inválido!" << endl;
                skillChoiceLoop = true;
            break;
        }
    }
    return nullptr;
}

// int* statsList(int opt, int& pht, int& pdm, int& msp, int& mht) {
//     switch(opt) {
//         case 1:
//             return &pht;
//         break;
//         case 2:
//             return &pdm;
//         break;
//         case 3:
//             return &msp;
//         break;
//         case 4:
//             return &mht;
//         break;

//         default:
//             return nullptr;
//         break;
//     }
// }

int main() {

    // Permite que o console imprima caracteres especiais
    SetConsoleOutputCP(CP_UTF8);

    // Define semente de números aleatórios baseada no horário atual
    srand(time(0));

    /* Atributos do jogador:
    0 - Pontos de vida;
    1 - Fator de dano;
    2 - Fator de magia;
    3 - Fator de velocidade;
    4 - Fator de defesa;
    5 - Contador de turno;
    6..11 - Valores base;
    12 - Cego */
    float playerStats[13] = { 120, 10, 10, 25, 1, 100, 120, 10, 10, 25, 1, 100, 0 };
    // Estado do jogador:
    bool playerVulnerable = false, // Define se o jogador está vulnerável a dano crítico
    playerCharge = false, // Primeira carga do fator de magia
    playerOvercharge = false; // Segunda carga do fator de magia

    /* Atributos do monstro:
    0 - Pontos de vida;
    1 - Fator de dano;
    2 - Fator de magia;
    3 - Fator de velocidade;
    4 - Fator de defesa;
    5 - Contador de turno;
    6..11 - Valores base;
    12 - Registro da habilidade Puxar Olhos usada uma vez */
    float monsterStats[13] = { 1200, 30, 30, 10, 1, 100, 1200, 30, 30, 10, 1, 100, 0 };
    // Estado do monstro:
    int monsterState = 4, // Define quais ações o monstro pode usar
    monsterChoice = 0; // Variável que armazena a escolha do monstro
    bool monsterTackle = false, // Registro se a habilidade investida já foi usada uma vez
    thickGrease = false; // Registro se o monstro está sob efeito da habilidade graxa densa

    // Contador de turnos
    // int turnSpeed = 10, turnTimer = 0;

    // Variáveis de controle 
    bool inBattle = true; // Variável de controle do loop de batalha
    char playerChoice; // Variável de controle do menu de ações do jogador
    int skillTimers[10] = {}; // Armazenamento de todos os temporizadores de habilidades
    func skillCallback[10] = {}; // Armazenamento da função a chamar após o temporizador
    // int* statCallback[10] = {}; // Armazenamento do atributo a ser manipulado
    bool procSkill[10] = {}; // Armazenamento para habilidades de efeito por turno

    // Variáveis de ponteiro para controle dinâmico das habilidades usadas
    func executeFunction = nullptr;
    // int* statPtr = nullptr;

    //Introdução da batalha
    cout << "Um monstro sanguinário surge das trevas da floresta." << endl;

    // Laço do jogo
    while(inBattle) {

        bool playerChoiceLoop = true; // Variável para controle do loop do menu

        // Reinicia variáveis gerais
        // int usedStat = 0;
        int skillTimer = 0;
        bool opt = false,
        procEnb = false;

        // Condição que inicia o turno do jogador
        if (playerStats[5] >= 100) { 

            //Reinicia variáveis ao início do turno do jogador
            playerVulnerable = false;
            if (!playerCharge && !playerOvercharge && playerStats[2] != playerStats[8]) {
                cout << "Seus poderes arcanos se assentam." << endl;
                playerStats[2] = playerStats[8];
            }            
            playerStats[4] = playerStats[10];

            // Laço que mantém o jogador no menu até escolher uma opção válida
            while(playerChoiceLoop) {

                // Garante que o laço será fechado ao final do while, exceto ocorra alguma condição específica durante o switch
                playerChoiceLoop = false;

                //Informativo de habilidades ativas
                for (int i = 0; i < 10; i++) {
                    if (skillCallback[i] == castFlamingWeaponMagic) {
                        cout << "A luz de sua espada ilumina a escuridão." << endl;
                    } else if (skillCallback[i] == castGreaseMagic) {
                        cout << "A criatura está coberta de graxa";
                        if (thickGrease) {
                            cout << " densa";
                        }
                        cout << "!" << endl;
                    } else if (skillCallback[i] == castIcyBreathMagic) {
                        cout << "Gelo ";
                        if (monsterStats[4] != monsterStats[10]) {
                            cout << "negro ";
                        }
                        cout << "encobre o monstro." << endl;
                    } else if (skillCallback[i] == castLightningBoltMagic) {
                        cout << "Ainda é possível sentir a eletricidade no ar." << endl;
                    } else if (skillCallback[i] == castFlamingGreaseMagic) {
                        cout << "O fogo que arde na carne da monstruosidade te aquece o espírito!" << endl;
                    } else if (skillCallback[i] == castSoftAndWetMagic) {
                        cout << "A criatura deixa um rastro de água por onde passa." << endl;
                    } else if (skillCallback[i] == castHotVaporMagic) {
                        cout << "Vapor quente cria uma neblina em torno da criatura." << endl;
                    } else if (skillCallback[i] == conjureEyePull) {
                        cout << "Você sente seus olhos sendo revirados e agulhados no vazio." << endl;
                    }
                }

                // Informa os pontos de vida do jogador e do inimigo
                cout << "Seus PV: " << playerStats[0] << endl;
                cout << "PV do monstro: " << monsterStats[0] << endl;

                // Menu de ações do jogador
                cout << "O que você faz?" << endl
                << "A - Atacar;" << endl 
                << "D - Defender;" << endl 
                << "H - Habilidades;" << endl 
                << "F - Fugir;" << endl 
                << "Comando: ";
                cin >> playerChoice;
            
                // Lista de execução das ações do jogador
                switch(playerChoice) {
                    case 'A':
                    case 'a':
                        // Condição que define se o jogador tem uma chance de acerto do ataque
                        if (playerStats[12] == 0) {
                            cout << "Você ataca o monstro e causa ";
                            calculateDamage(playerStats, monsterStats);
                            cout << endl;
                            checkInteraction(playerStats, monsterStats, skillCallback, skillTimer, skillTimers, procSkill, executeFunction, procEnb, 1, thickGrease);
                        // Condição caso esteja sob efeito da habilidade Puxar Olhos
                        } else {
                            int accuracy = rand() % 20;
                            if (accuracy <= 14) {
                                cout << "Você tenta acertar o monstro, balançando sua espada a esmo no ar, mas só consegue cortar o vento!" << endl;
                            } else {
                                cout << "Apesar de estar com a visão comprometida, você consegue desferir um golpe contra a criatura, causando ";
                                calculateDamage(playerStats, monsterStats);
                                cout << endl;
                                checkInteraction(playerStats, monsterStats, skillCallback, skillTimer, skillTimers, procSkill, executeFunction, procEnb, 1, thickGrease);
                            }
                        }
                                                
                        // if (usedStat) {
                        //     statPtr = statsList(usedStat, playerHealth, playerDamageFactor, monsterSpeedFactor, monsterHealth);
                        // }
                    break;

                    case 'D':
                    case 'd':
                        // A depender de quantas vezes o jogador use a defesa, uma mensagem diferente é mostrada através de condicionais
                        cout << "Você conjura um escudo mágico! Seus poderes arcanos se ";
                        // Através deste jogo de condicionais é possível acumular atributo de magia por um exponencial 2² 
                        if (playerOvercharge) {
                            cout << "mantém elevados";
                            playerStats[4] /= 2;
                        } else {
                            cout << "elevam";
                            if (playerCharge) {
                                cout << " ainda mais";
                                playerOvercharge = true;
                            } else {
                                playerCharge = true;
                            }                            
                            playerStats[2] *= 2;
                            playerStats[4] /= 2;
                        }      
                        cout << "!" << endl;                  
                    break;

                    case 'H':
                    case 'h':
                        // Armazena a habilidade escolhida em uma variável de verificação
                        executeFunction = abilitiesList(playerChoiceLoop); // Função que abre a lista de habilidades
                        // Variável condicional para o resultado da função de habilidade ativa
                        opt = checkSkillActive(skillCallback, executeFunction); // Função que verifica se a habilidade pode ser usada     
                        if (executeFunction) { // Caso uma habilidade tenha sido escolhida
                            // statPtr = statsList(usedStat, playerHealth, playerDamageFactor, monsterSpeedFactor, monsterHealth);
                            if (!opt) {
                                // Executa a habilidade e armazena o temporizador em uma variável para guardá-lo em uma lista posteriormente
                                skillTimer = executeFunction(playerStats, monsterStats, true);
                                // Condição para caso a habilidade de cura não tenha sido usada, reiniciando o laço da lista de ações
                                if (skillTimer < 0) {
                                    executeFunction = nullptr;
                                    if (skillTimer == -1) {
										skillTimer = 0;
                                        playerChoiceLoop = true;
                                    } else {
                                        break;
                                    }
                                }
                            }
                        } else if (!opt) {
                            // usedStat = 0;
                            playerChoiceLoop = true;
                            break;
                        } else {
                            break;
                        }
                        // Chamado da função que verifica interações entre habilidades
                        checkInteraction(playerStats, monsterStats, skillCallback, skillTimer, skillTimers, procSkill, executeFunction, procEnb, 2, thickGrease);                        
                    break;

                    case 'F':
                    case 'f':
                        // Condição de vitória alternativa, caso o jogador consiga obedecer todos os critérios para fuga
                        if (monsterStats[4] != monsterStats[10]) {
                            cout << "Com a criatura incapaz de se mover e se livrar do gelo negro, você faz sua escapada com sucesso, "
                            << "deixando para trás a silhueta do monstro sob a sombra das árvores!" << endl;
                            inBattle = false;
                        // Condição que deixa o jogador vulnerável a danos críticos ao tentar fugir sem preparo
                        } else {
                            cout << "Você tenta escapar, mas é inútil!" << endl;
                            playerStats[4] *= 2;
                            playerVulnerable = true;
                        }                        
                    break;
                    
                    default:
                        cout << "Comando inválido!" << endl;
                        playerChoiceLoop = true;
                    break;
                }
                // Condição que permite o atributo magia do jogador ser reinicializado
                if (playerChoice != 'D' && playerChoice != 'd') {
                    playerCharge = false;
                    playerOvercharge = false;
                }
                // Chamado da função que adiciona habilidades à lista de temporizadores ativos
                writeTimers(skillTimer, skillTimers, skillCallback, executeFunction, procEnb, procSkill);
            }

        // Reinicialização do contador de turno do jogador e soma da velocidade ao contador
            playerStats[5] = -playerStats[3];
        } playerStats[5] += playerStats[3];
        
        // Condição para sair do while na vitória alternativa
        if (!inBattle) {
            break;
        }

        // Condição de vitória
        if (monsterStats[0] <= 0) {
            inBattle = false;
            cout << "A forma da criatura se dissipa em sombras que se recolhem à floresta. Você venceu!" << endl;
            break;
        }

        // Turno do monstro
        if (monsterStats[5] >= 100 && monsterStats[3] > 0) { // Só age se não está sob efeito de uma desvantagem que zera sua velocidade
            
            // Condição para não sobrescrever valor do switch que levará ao default
            if (monsterChoice < monsterState) {
                monsterChoice = rand() % monsterState; // Gera um número aleatório para a ação do monstro
            }    
            
            // O número de cases define a probabilidade de uma ação acontecer
            switch(monsterChoice) {

                // Cases para o ataque básico
                case 0:
                case 1:
                case 2:
                case 3:
                    if (playerVulnerable) { // Considera se o jogador está vulnerável para um crítico
                        cout << "O monstro te ataca pelas costas e causa ";
                        calculateDamage(monsterStats, playerStats);
                        cout << " Acerto crítico!" << endl;;
                    } else {
                        cout << "O monstro te ataca e causa ";
                        calculateDamage(monsterStats, playerStats);
                        cout << endl;
                    }
                break;

                // Cases para iniciar a investida
                case 4:
                case 5:
                    cout << "A criatura se coloca com os membros agarrados ao chão e você consegue sentir a terra se movendo como um tapete "
                    << "sendo arrastado. Ela está pegando impulso." << endl;
                    monsterStats[1] *= 3;
                    monsterChoice = 10;
                break;

                // Cases para as habilidades do monstro (Puxar Olhos e Lâminas Sedentas)
                case 6:
                case 7:
                case 8:
                case 9:
                    if (playerStats[12] == 0) {
                        skillTimer = conjureEyePull(playerStats, monsterStats, true);
                        executeFunction = conjureEyePull;
                        writeTimers(skillTimer, skillTimers, skillCallback, executeFunction, procEnb, procSkill);
                    } else {
                        conjureDrainingBlades(playerStats, monsterStats, true);
                    }                    
                break;

                // Case para a investida
                default:
                    int accuracy = rand() % 20;
                    if (!monsterTackle) {
                        accuracy = 20;
                        monsterTackle = true;
                    }
                    if (accuracy < 10) {
                        cout << "O monstro tenta a investida, mas você é mais rápido e consegue desviar do ataque!" << endl;
                    } else {
                        cout << "Com uma investida que rompe o ar em um estampido impactante, você é atingido pela forma sombria da criatura. "
                        << "Você sofreu ";
                        calculateDamage(monsterStats, playerStats);
                        cout << endl;
                        monsterStats[1] = monsterStats[7];
                    }
					monsterChoice = 0;
                break;

            }

            // Condições que aumentam a dificuldade da batalha quanto menos pontos de vida o monstro tem
            if (monsterStats[0] <= 1000 && monsterState < 6) {
                cout << "Você escuta sussurros que parecem vindos de frestas na noite em um idioma nauseante. "
                << "A forma do monstro assume mais dois apêndices que se contorcem e se deslocam por sua silhueta." << endl;
                monsterStats[3] *= 3;
                monsterStats[9] *= 3;
                monsterState = 6;
            }
            if (monsterStats[0] <= 500 && monsterState < 8) {
                cout << "Os sussurros das sombras se tornam mais numerosos! Você os sente em sua pele, como lâminas, e por trás de seus olhos, "
                << "como mãos, tentando puxá-los para dentro de sua cabeça." << endl;
                monsterStats[1] *= 1.5f;
                monsterStats[7] *= 1.5f;
                monsterState = 8;
            }
            if (monsterStats[0] <= 200 && monsterState < 10) {
                cout << "Você começa a sentir - por baixo de sua pele, entre seus músculos, percorrendo suas artérias, entrando em "
                << "cada órgão e remexendo - uma centena de coisinhas rastejantes! Você quer gritar, mas elas parecem preencher "
                << "sua garganta e te sufocam! Esta loucura tem de acabar!" << endl;
                monsterStats[1] *= (4.f/3.f);
                monsterStats[7] *= (4.f/3.f);
                monsterStats[2] *= 2;
                monsterStats[8] *= 2;
                monsterStats[3] *= (4.f/3.f);
                monsterStats[9] *= (4.f/3.f);
                monsterStats[4] /= 2;
                monsterStats[10] /= 2;
                monsterState = 10;
            }

        // Reinicialização do contador de turno do monstro e soma da velocidade ao contador
            monsterStats[5] = -monsterStats[3];
        } monsterStats[5] += monsterStats[3];

        // Condição para derrota
        if (playerStats[0] <= 0) {
            inBattle = false;
            cout << "Um último suspiro escapa seus pulmões. Você morreu..." << endl;
            break;
        }

        // if (turnTimer == 100) {

        // Chamado da função que gerencia os temporizadores
        manageTimers(skillTimers, skillCallback, procSkill, playerStats, monsterStats, thickGrease);

        //     turnTimer = 0;
        // } turnTimer += turnSpeed;

        // if (cooldown > 0) {
        //     for (int i = 0; i < 10; i++) {
        //         if (cooldowns[i] == 0) {
        //             cooldowns[i] = cooldown;
        //             skillCallback[i] = executeFunction;
        //             statCallback[i] = statPtr;
        //             break;
        //         }
        //     }
        // }

        // for (int i = 0; i < 10; i++) {
        //     if (cooldowns[i] > 0) {
        //         cooldowns[i]--;
        //         if (cooldowns[i] == 0) {
        //             skillCallback[i](*statCallback[i], playerMagicFactor, false);
        //             skillCallback[i] = nullptr;
        //             statCallback[i] = nullptr;
        //         }
        //     }
        // }
    }

    cout << "Fim de jogo!" << endl;

    system("PAUSE");
    return 0;
}