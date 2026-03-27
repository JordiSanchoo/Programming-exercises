template <typename Clau>
pair<Clau, char> dicc<Clau>::insereix(const Clau &k) {
  pair<Clau,char> desequilibri(k, ' ');
  _arrel = insereix_rec(_arrel, k, desequilibri);
  return desequilibri;
}



template <typename Clau>
typename dicc<Clau>::node*
dicc<Clau>::insereix_rec(node* n, const Clau& k,
                         pair<Clau,char>& desequilibri) {
  if (n == NULL) {
    node* nou = new node;
    nou->_k = k;
    nou->_esq = nou->_dret = NULL;
    nou->_h = 1;
    return nou;
  }

  if (k < n->_k)
    n->_esq = insereix_rec(n->_esq, k, desequilibri);
  else if (n->_k < k)
    n->_dret = insereix_rec(n->_dret, k, desequilibri);
  else
    return n;  // clau repetida

  // Actualitzar altura
  n->_h = 1 + max(altura(n->_esq), altura(n->_dret));

  // Si ja s'ha trobat desequilibri més avall, no fer res
  if (desequilibri.second != ' ')
    return n;

  int fe = int(altura(n->_esq)) - int(altura(n->_dret));

  if (fe > 1) {
    desequilibri = make_pair(n->_k, 'E');
  }
  else if (fe < -1) {
    desequilibri = make_pair(n->_k, 'D');
  }

  return n;
}

