#define DATA_REGION_SIZE 256*1024
#define DIRTY_SIZE 128*1024

// A nova REGIÃO DE DADOS (256KB)
char data[DATA_REGION_SIZE] = {1};

// A nova REGIÃO DE CÓDIGO
// Esta função será mapeada como .text (r-xp)
// Será chamada na alínea g) para "sujar" 128KB da região de dados
void modify_128k() {
    for (int i = 0; i < DIRTY_SIZE; i++) {
        data[i] = 'a';
    }
}
