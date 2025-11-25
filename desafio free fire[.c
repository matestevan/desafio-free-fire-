
/*
 island_survival.c
 Mini-game de sobrevivência em C - Inventário, listas sequenciais e encadeadas,
 Selection Sort, Busca Binária, comparação entre estruturas, e "Torre de Fuga".
 Compilar: gcc -std=c11 -O2 -Wall -Wextra -o island_survival island_survival.c
 Autor: Gerado por Matheus Estevan (adaptar conforme necessário)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------- definições básicas ---------- */

#define MAX_NAME 64
#define INITIAL_CAPACITY 16

typedef enum {FOOD, WEAPON, TOOL, MATERIAL} ItemType;

const char *ItemTypeNames[] = {"FOOD", "WEAPON", "TOOL", "MATERIAL"};

typedef struct {
    char *name;        // nome do item
    ItemType type;     // tipo (food, weapon, tool, material)
    int priority;      // prioridade (quanto mais alto, mais importante)
    int quantity;      // quantidade empilhada
} Item;

/* ---------- helper para strings ---------- */
char *strdup_local(const char *s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (p) memcpy(p, s, n);
    return p;
}

/* ---------- LISTA SEQUENCIAL (VETOR DINÂMICO) como mochila ---------- */
typedef struct {
    Item *data;
    int size;
    int capacity;
} SeqList;

SeqList *seqlist_create(int capacity) {
    SeqList *l = malloc(sizeof(SeqList));
    if (!l) return NULL;
    l->capacity = capacity > 0 ? capacity : INITIAL_CAPACITY;
    l->size = 0;
    l->data = malloc(sizeof(Item) * l->capacity);
    if (!l->data) { free(l); return NULL; }
    return l;
}

void seqlist_free(SeqList *l) {
    if (!l) return;
    for (int i = 0; i < l->size; ++i) {
        free(l->data[i].name);
    }
    free(l->data);
    free(l);
}

void seqlist_resize(SeqList *l, int newcap) {
    if (!l) return;
    if (newcap <= l->capacity) return;
    Item *nd = realloc(l->data, sizeof(Item) * newcap);
    if (!nd) return;
    l->data = nd;
    l->capacity = newcap;
}

/* adiciona item; se existir (mesmo nome e tipo), aumenta quantity */
void seqlist_add(SeqList *l, const char *name, ItemType type, int priority, int quantity) {
    if (!l || !name) return;
    // procura item existente (mesmo nome e tipo)
    for (int i = 0; i < l->size; ++i) {
        if (strcmp(l->data[i].name, name) == 0 && l->data[i].type == type) {
            l->data[i].quantity += quantity;
            if (priority > l->data[i].priority) l->data[i].priority = priority;
            return;
        }
    }
    if (l->size >= l->capacity) seqlist_resize(l, l->capacity * 2);
    Item *it = &l->data[l->size++];
    it->name = strdup_local(name);
    it->type = type;
    it->priority = priority;
    it->quantity = quantity;
}

/* remove quantidade de item; se quantidade chega a 0, remove o elemento deslocando o vetor */
int seqlist_remove(SeqList *l, const char *name, ItemType type, int quantity) {
    if (!l || !name || quantity <= 0) return 0;
    for (int i = 0; i < l->size; ++i) {
        if (strcmp(l->data[i].name, name) == 0 && l->data[i].type == type) {
            if (l->data[i].quantity > quantity) {
                l->data[i].quantity -= quantity;
                return 1;
            } else {
                // remove completamente
                free(l->data[i].name);
                for (int j = i; j < l->size - 1; ++j) l->data[j] = l->data[j+1];
                l->size--;
                return 1;
            }
        }
    }
    return 0;
}

void seqlist_print(SeqList *l) {
    if (!l) return;
    printf("=== Mochila (SeqList) - %d itens ===\n", l->size);
    for (int i = 0; i < l->size; ++i) {
        Item *it = &l->data[i];
        printf("[%d] %s | Tipo: %s | Pri: %d | Qtde: %d\n", i, it->name, ItemTypeNames[it->type], it->priority, it->quantity);
    }
    printf("=================================\n");
}

/* ---------- LISTA ENCADEADA ---------- */
typedef struct Node {
    Item item;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    int size;
} LinkedList;

LinkedList *ll_create() {
    LinkedList *ll = malloc(sizeof(LinkedList));
    if (!ll) return NULL;
    ll->head = NULL;
    ll->size = 0;
    return ll;
}

void ll_free(LinkedList *ll) {
    if (!ll) return;
    Node *p = ll->head;
    while (p) {
        Node *n = p->next;
        free(p->item.name);
        free(p);
        p = n;
    }
    free(ll);
}

/* adiciona no início (exemplo) ou caso exista soma quantidade */
void ll_add(LinkedList *ll, const char *name, ItemType type, int priority, int quantity) {
    if (!ll || !name) return;
    Node *p = ll->head;
    while (p) {
        if (strcmp(p->item.name, name) == 0 && p->item.type == type) {
            p->item.quantity += quantity;
            if (priority > p->item.priority) p->item.priority = priority;
            return;
        }
        p = p->next;
    }
    Node *n = malloc(sizeof(Node));
    n->item.name = strdup_local(name);
    n->item.type = type;
    n->item.priority = priority;
    n->item.quantity = quantity;
    n->next = ll->head;
    ll->head = n;
    ll->size++;
}

int ll_remove(LinkedList *ll, const char *name, ItemType type, int quantity) {
    if (!ll || !name) return 0;
    Node *p = ll->head;
    Node *prev = NULL;
    while (p) {
        if (strcmp(p->item.name, name) == 0 && p->item.type == type) {
            if (p->item.quantity > quantity) {
                p->item.quantity -= quantity;
                return 1;
            } else {
                if (prev) prev->next = p->next;
                else ll->head = p->next;
                free(p->item.name);
                free(p);
                ll->size--;
                return 1;
            }
        }
        prev = p;
        p = p->next;
    }
    return 0;
}

void ll_print(LinkedList *ll) {
    if (!ll) return;
    printf("=== Mochila (LinkedList) - %d itens ===\n", ll->size);
    Node *p = ll->head;
    int idx = 0;
    while (p) {
        printf("[%d] %s | Tipo: %s | Pri: %d | Qtde: %d\n", idx++, p->item.name, ItemTypeNames[p->item.type], p->item.priority, p->item.quantity);
        p = p->next;
    }
    printf("=================================\n");
}

/* busca linear na lista encadeada (retorna quantidade encontrada ou 0) */
int ll_search(LinkedList *ll, const char *name, ItemType type) {
    if (!ll || !name) return 0;
    Node *p = ll->head;
    while (p) {
        if (strcmp(p->item.name, name) == 0 && p->item.type == type) return p->item.quantity;
        p = p->next;
    }
    return 0;
}

/* ---------- ALGORITMOS: Selection Sort (para SeqList) ---------- */

/* comparar por critério: 0=name, 1=type, 2=priority (decrescente) */
int compare_items(const Item *a, const Item *b, int criterion) {
    if (criterion == 0) {
        return strcmp(a->name, b->name);
    } else if (criterion == 1) {
        return (int)a->type - (int)b->type;
    } else { // priority (decrescente: maior prioridade vem primeiro)
        return b->priority - a->priority;
    }
}

/* selection sort adaptado (conta trocas e comparações para comparar estruturas) */
void seqlist_selection_sort(SeqList *l, int criterion, long *out_comparisons, long *out_swaps) {
    if (!l || l->size <= 1) return;
    long comps = 0, swaps = 0;
    for (int i = 0; i < l->size - 1; ++i) {
        int idx_min = i;
        for (int j = i + 1; j < l->size; ++j) {
            comps++;
            if (compare_items(&l->data[j], &l->data[idx_min], criterion) < 0) idx_min = j;
        }
        if (idx_min != i) {
            // swap items (shallow swap; strings pointers are moved)
            Item tmp = l->data[i];
            l->data[i] = l->data[idx_min];
            l->data[idx_min] = tmp;
            swaps++;
        }
    }
    if (out_comparisons) *out_comparisons = comps;
    if (out_swaps) *out_swaps = swaps;
}

/* ---------- BUSCA BINÁRIA (após ordenar por name) ---------- */
/* retorna índice do item com mesmo nome e tipo, ou -1; assumes sorted by name asc */
int seqlist_binary_search_by_name(SeqList *l, const char *name, ItemType type, int *out_index, long *out_steps) {
    if (!l || !name) return -1;
    int lo = 0, hi = l->size - 1;
    long steps = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        steps++;
        int cmp = strcmp(name, l->data[mid].name);
        if (cmp == 0) {
            // name matches, but type may differ; scan neighbors to find correct type
            // scan left
            int p = mid;
            while (p >= lo && strcmp(name, l->data[p].name) == 0) {
                if (l->data[p].type == type) { if (out_index) *out_index = p; if (out_steps) *out_steps = steps; return p; }
                p--;
            }
            // scan right
            p = mid + 1;
            while (p <= hi && strcmp(name, l->data[p].name) == 0) {
                if (l->data[p].type == type) { if (out_index) *out_index = p; if (out_steps) *out_steps = steps; return p; }
                p++;
            }
            if (out_steps) *out_steps = steps;
            return -1;
        } else if (cmp < 0) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    if (out_steps) *out_steps = steps;
    return -1;
}

/* ---------- Comparação prática entre estruturas ---------- */
/* vamos contar operações para buscar um item (linear vs binary on array) */
typedef struct {
    long linear_steps;
    long binary_steps;
    int found_linear;
    int found_binary;
} CompareResult;

/* executa busca linear no vetor e busca binária no vetor (após ordenar) e busca linear na lista encadeada */
CompareResult compare_searches(SeqList *arr, LinkedList *ll, const char *name, ItemType type) {
    CompareResult res = {0,0,0,0};
    // busca linear no arr (vetor)
    for (int i = 0; i < arr->size; ++i) {
        res.linear_steps++;
        if (strcmp(arr->data[i].name, name) == 0 && arr->data[i].type == type) { res.found_linear = 1; break; }
    }
    // busca linear em linked list
    Node *p = ll->head;
    while (p) {
        // count as one step each node
        res.linear_steps++;
        if (strcmp(p->item.name, name) == 0 && p->item.type == type) { res.found_linear = 1; break; }
        p = p->next;
    }
    // busca binária (assume arr está ordenado por name asc)
    int idx;
    long steps;
    int found = seqlist_binary_search_by_name(arr, name, type, &idx, &steps);
    res.binary_steps = steps;
    res.found_binary = (found >= 0) ? 1 : 0;
    return res;
}

/* ---------- Fases do Jogo e lógica de Torre de Fuga ---------- */

/* requisitos da torre: uma lista de componentes necessários (nome, tipo, qty) */
typedef struct {
    const char *name;
    ItemType type;
    int qty;
} Requirement;

/* Exemplo: torre precisa de 5 madeiras, 2 cordas (rope), 1 motor improvisado (metal) */
Requirement tower_requirements[] = {
    {"Wood", MATERIAL, 5},
    {"Rope", MATERIAL, 2},
    {"Metal", MATERIAL, 1},
    {"Nails", MATERIAL, 10},
    {"Plank", MATERIAL, 4},
    {NULL, 0, 0}
};

/* checa se mochila (seqlist) satisfaz requisitos */
int can_build_tower(SeqList *l) {
    if (!l) return 0;
    for (int i = 0; tower_requirements[i].name != NULL; ++i) {
        const char *reqname = tower_requirements[i].name;
        ItemType reqtype = tower_requirements[i].type;
        int need = tower_requirements[i].qty;
        int have = 0;
        for (int j = 0; j < l->size; ++j) {
            if (strcmp(l->data[j].name, reqname) == 0 && l->data[j].type == reqtype) { have = l->data[j].quantity; break; }
        }
        if (have < need) return 0;
    }
    return 1;
}

/* consome recursos para construir torre */
void build_tower(SeqList *l) {
    if (!l) return;
    if (!can_build_tower(l)) {
        printf("Você não possui recursos suficientes para construir a Torre de Fuga.\n");
        return;
    }
    for (int i = 0; tower_requirements[i].name != NULL; ++i) {
        seqlist_remove(l, tower_requirements[i].name, tower_requirements[i].type, tower_requirements[i].qty);
    }
    printf("Construção da Torre concluída! Você escapou da ilha!\n");
}

/* fases: 1 - chegada (coleta básica), 2 - sobrevivência (crafting e ordenação), 3 - fuga (construção da torre) */
void phase_one(SeqList *l, LinkedList *ll) {
    printf("\n--- Fase 1: Chegada e Coleta Básica ---\n");
    printf("Você chegou na ilha. Coletando itens básicos...\n");
    // itens coletados automaticamente
    seqlist_add(l, "Fruit", FOOD, 1, 6);
    seqlist_add(l, "Water", FOOD, 2, 4);
    seqlist_add(l, "Stick", MATERIAL, 1, 8);
    seqlist_add(l, "Rope", MATERIAL, 3, 1);
    // também adiciona em lista encadeada (modelo alternativo)
    ll_add(ll, "Fruit", FOOD, 1, 6);
    ll_add(ll, "Water", FOOD, 2, 4);
    ll_add(ll, "Stick", MATERIAL, 1, 8);
    ll_add(ll, "Rope", MATERIAL, 3, 1);
    printf("Itens adicionados à mochila (seq) e mochila (linked list).\n");
    seqlist_print(l);
}

void phase_two(SeqList *l, LinkedList *ll) {
    printf("\n--- Fase 2: Sobrevivência e Melhoria ---\n");
    printf("Você pode craftar embaralhar/combinar itens, organizar o inventário e testar buscas.\n");
    // permite fabricação simples: transformar 3 Sticks + 1 Rope -> Plank x1 and Nails x5
    int haveSticks = 0;
    for (int i = 0; i < l->size; ++i) if (strcmp(l->data[i].name, "Stick") == 0) haveSticks = l->data[i].quantity;
    int haveRope = 0;
    for (int i = 0; i < l->size; ++i) if (strcmp(l->data[i].name, "Rope") == 0) haveRope = l->data[i].quantity;
    if (haveSticks >= 3 && haveRope >= 1) {
        printf("Você craftou: Plank x1 e Nails x5 (consumindo Stick x3 e Rope x1)\n");
        seqlist_remove(l, "Stick", MATERIAL, 3);
        seqlist_remove(l, "Rope", MATERIAL, 1);
        seqlist_add(l, "Plank", MATERIAL, 3, 1);
        seqlist_add(l, "Nails", MATERIAL, 2, 5);
        // também espelhar na linked list
        ll_remove(ll, "Stick", MATERIAL, 3);
        ll_remove(ll, "Rope", MATERIAL, 1);
        ll_add(ll, "Plank", MATERIAL, 3, 1);
        ll_add(ll, "Nails", MATERIAL, 2, 5);
    } else {
        printf("Não foi possível craftar (recursos insuficientes). Faça mais coleta.\n");
    }
    seqlist_print(l);

    // demonstração: ordenar por ordem alfabética (name) usando Selection Sort
    printf("Ordenando mochila por NOME usando Selection Sort...\n");
    long comps, swaps;
    seqlist_selection_sort(l, 0, &comps, &swaps);
    printf("Selection Sort - comparações: %ld, trocas: %ld\n", comps, swaps);
    seqlist_print(l);

    // busca de itens: demonstrar busca binária por nome (precisa estar ordenado por name)
    printf("Buscando por 'Plank' usando Busca Binária (após ordenação)...\n");
    int idx;
    long steps;
    int found = seqlist_binary_search_by_name(l, "Plank", MATERIAL, &idx, &steps);
    if (found >= 0) {
        printf("'Plank' encontrado no índice %d (steps=%ld). Qtde=%d\n", idx, steps, l->data[idx].quantity);
    } else {
        printf("'Plank' NÃO encontrado (steps=%ld).\n", steps);
    }

    // comparar custos entre lista encadeada e vetor para procurar "Nails"
    printf("Comparando buscas (linear vs binária) para 'Nails'...\n");
    CompareResult cres = compare_searches(l, ll, "Nails", MATERIAL);
    printf("Linear steps total (arr+ll counting): %ld, Binary steps: %ld. FoundBinary=%d, FoundLinear=%d\n",
           cres.linear_steps, cres.binary_steps, cres.found_binary, cres.found_linear);
}

void phase_three(SeqList *l) {
    printf("\n--- Fase 3: Plano de Fuga - Torre de Fuga ---\n");
    printf("Para escapar você precisa construir a Torre de Fuga que exige recursos específicos.\n");
    printf("Requisitos:\n");
    for (int i = 0; tower_requirements[i].name != NULL; ++i) {
        printf(" - %s x%d\n", tower_requirements[i].name, tower_requirements[i].qty);
    }
    if (can_build_tower(l)) {
        printf("Você possui todos os recursos. Construindo...\n");
        build_tower(l);
    } else {
        printf("Recursos insuficientes. Tente coletar/ craftar mais.\n");
        seqlist_print(l);
    }
}

/* ---------- interface simplificada (menu) ---------- */

void print_menu() {
    printf("\n=== Mini-game Ilha (Menu) ===\n");
    printf("1) Mostrar mochila (vetor)\n");
    printf("2) Mostrar mochila (lista encadeada)\n");
    printf("3) Coletar item manualmente (adicionar)\n");
    printf("4) Remover item manualmente\n");
    printf("5) Executar Fase 1 (coleta automática)\n");
    printf("6) Executar Fase 2 (craft, sort, busca)\n");
    printf("7) Executar Fase 3 (construir torre e tentar escapar)\n");
    printf("8) Ordenar mochila por prioridade (desc) usando Selection Sort\n");
    printf("9) Buscar item por nome (binária - exige ordenação por nome)\n");
    printf("0) Sair\n");
    printf("=============================\n");
    printf("Escolha: ");
}

int read_int_line() {
    char buf[128];
    if (!fgets(buf, sizeof(buf), stdin)) return -1;
    return atoi(buf);
}

ItemType parse_type(const char *s) {
    if (!s) return MATERIAL;
    if (strcasecmp(s, "FOOD") == 0 || strcasecmp(s, "Comida") == 0) return FOOD;
    if (strcasecmp(s, "WEAPON") == 0 || strcasecmp(s, "Arma") == 0) return WEAPON;
    if (strcasecmp(s, "TOOL") == 0 || strcasecmp(s, "Ferramenta") == 0) return TOOL;
    return MATERIAL;
}

int main(void) {
    srand((unsigned)time(NULL));
    SeqList *seq = seqlist_create(INITIAL_CAPACITY);
    LinkedList *ll = ll_create();
    if (!seq || !ll) { printf("Erro de memória.\n"); return 1; }

    printf("Bem-vindo ao Mini-game da Ilha!\n");
    int running = 1;
    while (running) {
        print_menu();
        int choice = read_int_line();
        char buffer[256];
        switch (choice) {
            case 1:
                seqlist_print(seq);
                break;
            case 2:
                ll_print(ll);
                break;
            case 3:
                printf("Nome do item: ");
                if (!fgets(buffer, sizeof(buffer), stdin)) break;
                buffer[strcspn(buffer, \"\\n\")] = '\\0';
                printf("Tipo (FOOD/WEAPON/TOOL/MATERIAL): ");
                char typestr[64];
                if (!fgets(typestr, sizeof(typestr), stdin)) break;
                typestr[strcspn(typestr, \"\\n\")] = '\\0';
                ItemType itype = parse_type(typestr);
                printf("Prioridade (inteiro, maior = mais importante): ");
                int pri = read_int_line();
                printf("Quantidade: ");
                int qty = read_int_line();
                if (qty <= 0) qty = 1;
                seqlist_add(seq, buffer, itype, pri, qty);
                ll_add(ll, buffer, itype, pri, qty);
                printf("Item adicionado.\n");
                break;
            case 4:
                printf("Nome do item a remover: ");
                if (!fgets(buffer, sizeof(buffer), stdin)) break;
                buffer[strcspn(buffer, \"\\n\")] = '\\0';
                printf("Tipo (FOOD/WEAPON/TOOL/MATERIAL): ");
                if (!fgets(typestr, sizeof(typestr), stdin)) break;
                typestr[strcspn(typestr, \"\\n\")] = '\\0';
                itype = parse_type(typestr);
                printf("Quantidade a remover: ");
                qty = read_int_line();
                if (qty <= 0) qty = 1;
                int r1 = seqlist_remove(seq, buffer, itype, qty);
                int r2 = ll_remove(ll, buffer, itype, qty);
                if (r1 || r2) printf("Removido com sucesso (se existia).\n"); else printf("Item não encontrado.\n");
                break;
            case 5:
                phase_one(seq, ll);
                break;
            case 6:
                phase_two(seq, ll);
                break;
            case 7:
                phase_three(seq);
                break;
            case 8:
                printf("Ordenando por PRIORIDADE (desc) usando Selection Sort...\n");
                long comps, swaps;
                seqlist_selection_sort(seq, 2, &comps, &swaps);
                printf("Comparações: %ld, Trocas: %ld\n", comps, swaps);
                seqlist_print(seq);
                break;
            case 9:
                printf("Buscar nome (binária - certifique-se que está ordenado por NOME): ");
                if (!fgets(buffer, sizeof(buffer), stdin)) break;
                buffer[strcspn(buffer, \"\\n\")] = '\\0';
                int idx; long steps;
                int f = seqlist_binary_search_by_name(seq, buffer, MATERIAL, &idx, &steps); // tipo genérico MATERIAL
                if (f >= 0) printf("Encontrado '%s' no índice %d (steps=%ld). Qtde=%d\n", buffer, idx, steps, seq->data[idx].quantity);
                else printf("Não encontrado (steps=%ld)\n", steps);
                break;
            case 0:
                running = 0;
                break;
            default:
                printf("Opção inválida.\n");
        }
    }

    seqlist_free(seq);
    ll_free(ll);
    printf("Obrigado por jogar! Até a próxima.\n");
    return 0;
}
