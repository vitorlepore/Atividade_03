#define SIM_SCGC5    (*((volatile unsigned int*)0x40048038)) // Habilitando o Clock
#define PORTB_PCR19  (*((volatile unsigned int*)0x4004A04C)) // Pin Control Register do Pino 19
#define GPIOB_PDDR   (*((volatile unsigned int*)0x400FF054)) // Port Data Direction Register
#define GPIOB_PSOR   (*((volatile unsigned int*)0x400FF044)) // Port Set Output Register (Seta = 1)
#define GPIOB_PCOR   (*((volatile unsigned int*)0x400FF048)) // Port Clear Output Register (Limpa = 0)


// Função de espera

void delayMs(int n) {
    volatile int i;
    volatile int j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7000; j++) {}
    }
}

int main(void) {

    // Habilitando o clock da porta B. A porta B é ativada escrevendo '1' no bit 10, (0x0400 em hexadecimal)
    SIM_SCGC5 |= 0x0400;

    // Configurando o Pino 19 (Pin Control Register) para funcionar como GPIO (Alternative 1), o MUX (bits 10-8) deve ser 001
    // 001 no bit 8 = 0x0100
    PORTB_PCR19 = 0x0100;

    // Setando a direção do Pino 19 para Saída, colocando o bit 19 do PDDR em '1'
    GPIOB_PDDR |= (1 << 19);

    // Loop Infinito
    while (1) {

        // Habilitando a saída (Acender LED) , "limpa" (clear) o bit 19 para acender
        GPIOB_PCOR = (1 << 19);

        // Função de Espera 1000 milissegundos (1 segundo) ligado
        delayMs(1000);

        // Desabilitando a saída (Apagar LED), "seta" o bit 19 para nível alto, o que desliga o LED
        GPIOB_PSOR = (1 << 19);

        // Função de Espera 1000 milissegundos (1 segundo) desligado >> Total = 2 segundos de período
        delayMs(1000);
    }

    return 0;
}