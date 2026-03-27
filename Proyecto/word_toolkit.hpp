#ifndef _WORD_TOOLKIT_HPP
#define _WORD_TOOLKIT_HPP
#include <string>
#include <list>
#include <esin/error>

using namespace std;

namespace word_toolkit {

  /* Pre:  Cert 
     Post: Retorna cert si i només si les lletres de l'string s estan 
     en ordre lexicogràfic ascendent. */
  bool es_canonic(const string& s) throw() {
   bool canonic = false;
    if (s.length() <= 1) {
      return true;  
    }
    else{
      for (int i = 1; i < s.length(); ++i) {
         if (s[i] < s[i-1]) {
         return false;  
         }
      }
    }

  }

  /* Pre:  Cert 
     Post: Retorna l'anagrama canònic de l'string s. 
     Veure la classe anagrames per saber la definició d'anagrama canònic. */
  string anagrama_canonic(const string& s) throw(){
    string canonic = s;
    sort(canonic.begin(), canonic.end());
    return canonic;
  }

  /* Pre: L és una llista no buida de paraules formades exclusivament
     amb lletres majúscules de la 'A' a la 'Z' (excloses la 'Ñ', 'Ç',
     majúscules accentuades, ...). 
     Post: Retorna el caràcter que no apareix a l'string excl i és
     el més freqüent en la llista de paraules L.
     En cas d'empat, es retornaria el caràcter alfabèticament menor.
     Si l'string excl inclou totes les lletres de la 'A' a la 'Z' es 
     retorna el caràcter '\0', és a dir, el caràcter de codi ASCII 0. */
  char mes_frequent(const string& excl, const list<string>& L) throw(){
    int freq[26] = {0};
    for (list<string>::const_iterator it = L.begin(); it!= L.end(); ++it) {
      string p = *it;
      for (int i = 0; i < p.length(); ++i) {
        if (excl.find(p[i]) == string::npos) {
          ++freq[p[i] - 'A'];
        }
      }
    }
    int max_freq = 0;
    char most_frequent = '\0';
    for (int i = 0; i < 26; ++i) {
      if (freq[i] > max_freq) {
        max_freq = freq[i];
        most_frequent = 'A' + i;
      }
    }
    return most_frequent;
  }
};
#endif
