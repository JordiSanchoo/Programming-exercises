template <typename T>
class Abin {
  public:
    Abin(): _arrel(NULL) {};
    // Pre: cert
    // Post: El resultat és un arbre sense cap element.

    Abin(Abin<T> &ae, const T &x, Abin<T> &ad);
    // Pre: cert
    // Post: El resultat és un arbre amb un element i dos subarbres.

    // Destructora
    ~Abin();
    // Assignació
    Abin<T>& operator=(const Abin<T>& a);

    // No està disponible el constructor per còpia
    Abin(const Abin<T> &a) = delete;

    // operador << d’escriptura
    template <class U> friend std::ostream& operator<<(std::ostream&, const Abin<U> &a);

    // operador >> de lectura
    template <class U> friend std::istream& operator>>(std::istream&, Abin<U> &a);

    void suma_2_arbres(const Abin<T> &a);
    // Pre: A1 = arbre del p.i, A2 = a
    // Post: Modifica l’arbre del p.i. per tal de guardar un arbre que sigui
    // la suma dels arbres A1 i A2. L’arbre a no es modifica.

  private:
    struct node {
      node* f_esq;
      node* f_dret;
      T info;
    };
    node* _arrel;
    static void esborra_nodes(node* m);
    // Pre: m apunta a un node d’un arbre binari o a nullptr si és buit.
    // Post: Esborra tots els nodes de l’arbre apuntat per m.
    static node* copia_nodes(node* m);
    // Pre: m apunta a un node d’un arbre binari o a nullptr si és buit.
    // Post: Retorna un punter que apunta a l’arrel d’un arbre còpia de l’apuntat per m.
    static void print_nodes(node* m, ostream &os, string d1);
    // Pre: m apunta a un node d’un arbre binari o a nullptr si és buit.
    // Post: Imprimeix per canal de sortida os el contingut de l’arbre apuntat per m afegint a cada línia el prefix d1.

    // Aquí va l’especificació dels mètodes privats addicionals
};


template <typename T>
void Abin<T>::suma_2_arbres(const Abin<T> &a){
}









