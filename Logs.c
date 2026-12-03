#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_MAX_LEN 1024
#define MAX_FAILS 3

//struct
typedef struct
{
    char ip[16];
    int count;
}Entry;

//Vetores dinâmicos!
Entry *entries = NULL;
int size = 0;
int capacity = 0;

//Encontrar IP
int find_ip(Entry *entries, int size, const char *ip)
{
    for (int i = 0; i <= size -1; i++)
    {
        if (strcmp(entries[i].ip, ip) == 0)
        {
            return i;
        }
    }

    return -1; 
}

int compare_entries(const void *a, const void *b)
{
    const Entry *ea = (const Entry *)a;
    const Entry *eb = (const Entry *)b;
    return eb->count - ea->count;
}

//Função principal
int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Uso: %s <arquivo.log>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (f == NULL) 
    {
        perror("Erro ao abrir arquivo"); 
        return 1;
    }
    char line[LINE_MAX_LEN];
    int failed = 0;

    while (fgets(line, sizeof(line), f) != NULL)
    {
        size_t len = strlen(line);

        if (len > 0 && line[len - 1] != '\n')
        {
            printf("linha truncada\n");
        }

       if (strstr(line, "Failed password") != NULL)
       {
        failed++;

        char ip[16];
        char *p = strstr(line, "from ");

        if (p != NULL && sscanf(p + 5, "%15s", ip) == 1)
        {
            int idx = find_ip(entries, size, ip);

            if (idx != -1)
            {
                // IP já existe: soma 1 na ficha dele
                entries[idx].count++;
            }
            
            else
            {
                // IP novo: cresce o vetor se estiver cheio
                if (size == capacity)
                {
                    int new_capacity = (capacity == 0) ? 4 : capacity * 2;
                    Entry *tmp = realloc(entries, new_capacity * sizeof(Entry));

                    if (tmp == NULL)
                    {
                        perror("Erro de memória");
                        free(entries);
                        fclose(f);
                        return 1;
                    }

                    entries = tmp;
                    capacity = new_capacity;
                }

                // copia o IP para a nova ficha (não dá para usar "=" com arrays)
                strcpy(entries[size].ip, ip);
                entries[size].count = 1;
                size++;
            }
        }
    }
}

    printf("\nTotal de falhas: %d\n", failed);
    printf("\n=== Falhas por IP ===\n");

    qsort(entries, size, sizeof(Entry), compare_entries);
    for (int i = 0; i < size; i++)
    {
        printf("%-16s %d", entries[i].ip, entries[i].count);

        if (entries[i].count >= MAX_FAILS)
        {
            printf(" <-- POSSÍVEL BRUTE FORCE");
        }

        printf("\n");
    }

    free(entries);
    fclose(f);
    return 0;
}