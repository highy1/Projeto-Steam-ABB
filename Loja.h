#ifndef LOJA_H
#define LOJA_H

#include "Jogo.h"
#include "Biblioteca.h"

class Loja {

	jogo* root;

	void search(int cod, jogo*& ptr, jogo* t);

	void reembolsar(jogo j, jogo*& t);

	bool comprar(jogo j, jogo*& t);

	void displayLoja(jogo* t);

	bool searchbycod(int c, jogo* t);

	void inserir(jogo j, jogo*& t);

	void clear(jogo*& t);

public:

	Loja();

	~Loja();

	bool empty();

	void search(int cod, jogo*& ptr);

	void reembolsar(jogo j, Biblioteca& b);

	bool comprar(jogo j, Biblioteca& b);

	void displayLoja();

	void displayGame(jogo* j);

	bool searchbycod(int c);

	void inserir(jogo j);

	void clear();

};

#endif
