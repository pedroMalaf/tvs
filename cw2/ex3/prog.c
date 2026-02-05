#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/mman.h> 
#include <string.h>   
#include <dlfcn.h>

#define DATA_SIZE 16*1024*1024
#define TWO_MB 2*1024*1024

char info[DATA_SIZE];
char data[DATA_SIZE] = {1};

// primeiro xp é .text (código), depois temos o read-only data (.rodata), depois o .data (dados inicializados, RW) e por fim o .bss (não inicializado, RW)
// o tamanho do segmento .data corresponde aos 16MB do array data
// heap é utilizado para alocações dinâmicas (malloc, calloc, realloc)
// stack é utilizado para variáveis locais e chamadas de funções

int main() {	
	printf("PID: %u\n", getpid());

	const long PAGE_SIZE = sysconf(_SC_PAGE_SIZE);
	printf("PAGE_SIZE: %ld\n", PAGE_SIZE);

	printf("#1 (press ENTER to continue)"); getchar();

	// O BSS é inicializado a 0. não está associado a nenhum ficheiro 
	// É RW

	for (int i = 0; i < TWO_MB; i += PAGE_SIZE) {
    	info[i] = 1;
	}
	
	printf("#2 (press ENTER to continue)"); getchar();

	// para obtermos o máximo impacto em private clean, precisamos de ler do segmento .data.
	// private utilizado apenas por um processo
	// shared utilizado por vários processos
	// clean significa que não foi modificado
	// dirty significa que foi modificado
	// como o array não foi modificado, as páginas estão em private clean

	volatile char temp_b; // Use volatile to prevent optimizer from removing the read
    for (int i = 0; i < 128; i++) {
        temp_b = data[i * PAGE_SIZE]; // Read 1 byte from 128 different pages
    }
	
	printf("#3 (press ENTER to continue)"); getchar();

	// rss é o tamanho total da memória física utilizada pelo processo
	// inclui toda a memória privada e partilhada do processo
	// pss é a parte proporcional da memória utilizada por um processo
	// inclui toda a memória privada do processo e uma parte da memória partilhada
	// inclui uma fração da memória partilhada, dividida pelo número de processos que a estão a utilizar
	// após o fork as páginas do segmento estão marcadas com COW (copy-on-write)
	// ou seja, são partilhadas entre o pai e o filho até que um dos processos tente escrever nelas
	// nesse momento, a página é copiada para o processo que tentou escrever, tornando-se privada (dirty) desse processo

	pid_t pid_c;

    pid_c = fork();

    if (pid_c > 0) {
        // Processo PAI
        printf("Father (PID: %u) created son (PID: %u).\n", getpid(), pid_c);
        printf("The son will sleep for 30s, sharing the .bss.\n");
    } else if (pid_c == 0) {
        // Processo FILHO
        sleep(30); // Mantém as páginas partilhadas por 30s
        exit(0);   // Termina o processo filho
    } else {
        perror("fork");
    }

	printf("#4 (press ENTER to continue)"); getchar();

	// Se o processo pai escrever nas páginas partilhadas, estas serão copiadas para o processo pai
	// O conteúdo do shared clean que é alterado pelo pai torna-se private dirty do pai
	// O processo filho mantém as páginas originais, que continuam partilhadas (shared clean)
	// O rss não se altera, pois o total de memória física utilizada pelos dois processos permanece o mesmo

    for (int i = 0; i < 128; i++) {
        data[i * PAGE_SIZE] = 2; 
    }

    printf("Father (PID: %u) is waiting for son (PID: %u) to finish...\n", getpid(), pid_c);
    waitpid(pid_c, NULL, 0);
    printf("Son finished.\n");

	printf("#5 (press ENTER to continue)"); getchar();

	// Para aumentar o Rss do .data escrevemos em páginas que ainda não estejam em memória 
	// O rss não aumentou exatamente 256KB. o kernel descartou 52 private clean pages 
    for (int i = 128; i < 128 + 64; i++) {
        data[i * PAGE_SIZE] = 3;
    }

	printf("#6 (press ENTER to continue)"); getchar();

    // carregamos a biblioteca partilhada e obtemos o size pretendido
    // rss ficou a 44kB, o que significa que a maior parte da região mapeada ainda não está em memória física 

    void *lib_handle = NULL;
    void (*func_from_lib)() = NULL;

    lib_handle = dlopen("./libex3.so", RTLD_LAZY);
    printf("shared library loaded\n");
    
    printf("#7 (press ENTER to continue)"); getchar();

    if (lib_handle != NULL) {
        func_from_lib = dlsym(lib_handle, "modify_128k");
        
        if (func_from_lib == NULL) {
             fprintf(stderr, "error finding 'modify_128k': %s\n", dlerror());
        } else {
            // ao chamar a função, 128KB da região de dados são modificados, tornando-se assim private dirty
            func_from_lib();
        }
    }
    
    printf("END (press ENTER to continue)"); getchar();
	return 0;
}
