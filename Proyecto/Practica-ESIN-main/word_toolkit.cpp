#include "word_toolkit.hpp"

  /* Pre:  Cert 
     Post: Retorna cert si i només si les lletres de l'string s estan 
     en ordre lexicogràfic ascendent. */
bool word_toolkit::es_canonic(const string& s) throw(){
	bool canonic=true;
	int mida=s.size();
	if (mida>1){
		for (int i=1; i<mida and canonic==true; i++){
			if (s[i-1] > s[i]) canonic=false;
		}
	}
	return canonic;
}

  /* Pre:  Cert 
     Post: Retorna l'anagrama canònic de l'string s. 
     Veure la classe anagrames per saber la definició d'anagrama canònic. */
string word_toolkit::anagrama_canonic(const string& s) throw(){
	  string canonic = s;
	  sort (canonic.begin(), canonic.end());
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
char word_toolkit::mes_frequent(const string& excl, const list<string>& L) throw(){
	int freq[26] = {0};
	bool excluidos[26] = {false};
	int mida_excl=excl.size();
  	for (int i = 0; i < mida_excl; ++i) {   //Cost = 𝜃(m)lineal
     	excluidos[excl[i] - 'A'] = true;
  	}

  	//Recorremos la lista de palabras
  	list<string>::const_iterator it = L.begin();
  	while (it != L.end()) {                  //Cost = n*k
    const string& paraula = *it;
    //Recorremos cada palabra y aumentamos la freqüencia de los caracteres excluidos
    int mida_par=paraula.size();
    for (int i = 0; i < mida_par; ++i) {
      	if (excluidos[paraula[i] - 'A'] == false) {
        ++freq[paraula[i] - 'A'];
      	}
    }
    ++it;
  	}

  	//Buscamos el carácter con mayor frecuencia
  	int max_freq = 0;
  	char max_char = '\0';
  	for (int i = 0; i < 26; ++i) {         //Cost: 𝜃(1)
		if (excluidos[i] == false && freq[i] > max_freq) {
		  	max_freq = freq[i];
      		max_char = 'A' + i;
    	}
  	}

  	return max_char;
}

//Cost = O(m + n+k)






