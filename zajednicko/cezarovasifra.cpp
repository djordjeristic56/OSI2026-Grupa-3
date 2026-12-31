#include"cezarovasifra.h"

std::string CezarovaSifra::sifruj(const std::string&tekst){
    std::string novi;
    int i = 0;

    while(tekst[i] != '\0'){
        novi += (tekst[i] - 32 +3) %95 +32;
        i++;
    }

    return novi;

}

std::string CezarovaSifra::desifruj(const std::string& tekst){
    std::string novi;
    int i = 0;

    while(tekst[i] != '\0'){
        novi += (tekst[i] - 32 -3+95) %95 +32;
        i++;
    }

    return novi;

}