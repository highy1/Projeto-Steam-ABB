#pragma once
#include <string>

struct jogo {
	std::string titulo;
	std::string genero;
	int preco;
	int codigo;
	jogo* esquerda;
	jogo* direita;
};