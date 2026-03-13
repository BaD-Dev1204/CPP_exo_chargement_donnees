#ifndef TABLEAU_H
#define TABLEAU_H

// Recherche dichotomique
const void* bsearch_c(const void* key, const void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void *context);

// Recherche séquentielle
const void* lfind_c(const void* key, const void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void* context);

// Tri "rapide"
void qsort_c(void* base, size_t num, size_t width, int(*compare)(const void*, const void*, const void*), const void *context);

#endif//TABLEAU_H