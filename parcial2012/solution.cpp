template <typename T>
    class llista {
    //Constructor per copia
    llista(const llista<T>  &l);
    unique (llista<T> &l);
    private:
    // Llista doblement enllaçada, no circular i sense element fantasma.
    struct node {
        T info;
        node *seg;
        node *ant;
    };
    node* _head;
    int _size;
    };

    template <typename T>
    llista<T>::llista() {
        _head = nullptr;
        _size = 0;
    };

    template <typename T>
    llista<T>::llista(const llista<T> &l) : _size(l._size), _head(nullptr) {

        node *aux = l._head;
        node *pant = nullptr;
        while(aux != nullptr){
            node *pnou = new node;
            pnou->info = aux->info;
            if (pant == nullptr){
                _head = pnou;
                pnou->ant = nullptr;
                pnou->seg = nullptr;
            }
            else{
                pnou->ant = pant;
                pnou->seg = nullptr;
                pant->seg = pnou;
            }
            pant = pnou;
            aux = aux->seg;
        }
    }
    template <typename T>
    void llista<T>::unique(llista<T> &l) {
        node *aux = l._head;
            while (aux != nullptr){
                node *aux2 = aux->seg;
                while (aux2 != nullptr){
                    if (aux->info == aux2->info){
                        aux2->ant->seg = aux2->seg;
                        if (aux2->seg != nullptr){
                            aux2->seg->ant = aux2->ant;
                        }
                        node *aux3 = aux2;
                        aux2 = aux2->seg;
                        delete aux3;
                        _size--;
                    }
                }
            }
    }
