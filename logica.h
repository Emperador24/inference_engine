//
// Created by Samuel Emperador on 10/4/25.
//

#ifndef LOGICA_H
#define LOGICA_H

#include <string>
#include <vector>
#include <memory>
#include <iostream>

// Declaraciones adelantadas
class Termino;
class Constante;
class Variable;
class Funcion;
class Predicado;
class Formula;
class Negacion;
class Conjuncion;
class Disyuncion;
class Implicacion;
class ParaTodo;
class Existe;
class Literal;
class Clausula;

// ---------------------
// TERMINOS
// ---------------------
class Termino {
public:
    std::string nombre;

    Termino(const std::string& n) : nombre(n) {}
    virtual ~Termino() = default;

    virtual bool esVariable() const { return false; }
    virtual bool esFuncion() const { return false; }
    virtual bool esConstante() const { return false; }
    virtual std::string toString() const { return nombre; }
    virtual std::shared_ptr<Termino> clone() const = 0;
};

class Constante : public Termino {
public:
    Constante(const std::string& n) : Termino(n) {}
    bool esConstante() const override { return true; }
    std::shared_ptr<Termino> clone() const override {
        return std::make_shared<Constante>(nombre);
    }
};

class Variable : public Termino {
public:
    Variable(const std::string& n) : Termino(n) {}
    bool esVariable() const override { return true; }
    std::shared_ptr<Termino> clone() const override {
        return std::make_shared<Variable>(nombre);
    }
};

class Funcion : public Termino {
public:
    std::vector<std::shared_ptr<Termino>> argumentos;

    Funcion(const std::string& n, const std::vector<std::shared_ptr<Termino>>& args)
        : Termino(n), argumentos(args) {}

    bool esFuncion() const override { return true; }

    std::string toString() const override {
        std::string result = nombre + "(";
        for (size_t i = 0; i < argumentos.size(); ++i) {
            result += argumentos[i]->toString();
            if (i < argumentos.size() - 1) result += ", ";
        }
        result += ")";
        return result;
    }

    std::shared_ptr<Termino> clone() const override {
        std::vector<std::shared_ptr<Termino>> nuevos_args;
        for (const auto& arg : argumentos) {
            nuevos_args.push_back(arg->clone());
        }
        return std::make_shared<Funcion>(nombre, nuevos_args);
    }
};

// ---------------------
// PREDICADOS
// ---------------------
class Predicado {
public:
    std::string nombre;
    std::vector<std::shared_ptr<Termino>> argumentos;

    Predicado(const std::string& n, const std::vector<std::shared_ptr<Termino>>& args)
        : nombre(n), argumentos(args) {}

    std::string toString() const {
        std::string result = nombre + "(";
        for (size_t i = 0; i < argumentos.size(); ++i) {
            result += argumentos[i]->toString();
            if (i < argumentos.size() - 1) result += ", ";
        }
        result += ")";
        return result;
    }

    std::shared_ptr<Predicado> clone() const {
        std::vector<std::shared_ptr<Termino>> nuevos_args;
        for (const auto& arg : argumentos) {
            nuevos_args.push_back(arg->clone());
        }
        return std::make_shared<Predicado>(nombre, nuevos_args);
    }
};

// ---------------------
// FORMULAS LOGICAS
// ---------------------
class Formula {
public:
    virtual ~Formula() = default;
    virtual std::string toString() const = 0;
    virtual std::shared_ptr<Formula> clone() const = 0;
};

class Negacion : public Formula {
public:
    std::shared_ptr<Formula> operando;

    Negacion(std::shared_ptr<Formula> op) : operando(op) {}

    std::string toString() const override {
        return "~" + operando->toString();
    }

    std::shared_ptr<Formula> clone() const override {
        return std::make_shared<Negacion>(operando->clone());
    }
};

class Conjuncion : public Formula {
public:
    std::shared_ptr<Formula> izquierda;
    std::shared_ptr<Formula> derecha;

    Conjuncion(std::shared_ptr<Formula> izq, std::shared_ptr<Formula> der)
        : izquierda(izq), derecha(der) {}

    std::string toString() const override {
        return "(" + izquierda->toString() + " & " + derecha->toString() + ")";
    }

    std::shared_ptr<Formula> clone() const override {
        return std::make_shared<Conjuncion>(izquierda->clone(), derecha->clone());
    }
};

class Disyuncion : public Formula {
public:
    std::shared_ptr<Formula> izquierda;
    std::shared_ptr<Formula> derecha;

    Disyuncion(std::shared_ptr<Formula> izq, std::shared_ptr<Formula> der)
        : izquierda(izq), derecha(der) {}

    std::string toString() const override {
        return "(" + izquierda->toString() + " | " + derecha->toString() + ")";
    }

    std::shared_ptr<Formula> clone() const override {
        return std::make_shared<Disyuncion>(izquierda->clone(), derecha->clone());
    }
};

class Implicacion : public Formula {
public:
    std::shared_ptr<Formula> antecedente;
    std::shared_ptr<Formula> consecuente;

    Implicacion(std::shared_ptr<Formula> ant, std::shared_ptr<Formula> cons)
        : antecedente(ant), consecuente(cons) {}

    std::string toString() const override {
        return "(" + antecedente->toString() + " -> " + consecuente->toString() + ")";
    }

    std::shared_ptr<Formula> clone() const override {
        return std::make_shared<Implicacion>(antecedente->clone(), consecuente->clone());
    }
};

class PredicadoFormula : public Formula {
public:
    std::shared_ptr<Predicado> predicado;

    PredicadoFormula(std::shared_ptr<Predicado> pred) : predicado(pred) {}

    std::string toString() const override {
        return predicado->toString();
    }

    std::shared_ptr<Formula> clone() const override {
        return std::make_shared<PredicadoFormula>(predicado->clone());
    }
};

class ParaTodo : public Formula {
public:
    std::shared_ptr<Variable> variable;
    std::shared_ptr<Formula> formula;

    ParaTodo(std::shared_ptr<Variable> var, std::shared_ptr<Formula> form)
        : variable(var), formula(form) {}

    std::string toString() const override {
        return "FORALL " + variable->nombre + "." + formula->toString();
    }

    std::shared_ptr<Formula> clone() const override {
        return std::make_shared<ParaTodo>(
            std::dynamic_pointer_cast<Variable>(variable->clone()),
            formula->clone()
        );
    }
};

class Existe : public Formula {
public:
    std::shared_ptr<Variable> variable;
    std::shared_ptr<Formula> formula;

    Existe(std::shared_ptr<Variable> var, std::shared_ptr<Formula> form)
        : variable(var), formula(form) {}

    std::string toString() const override {
        return "EXISTS " + variable->nombre + "." + formula->toString();
    }

    std::shared_ptr<Formula> clone() const override {
        return std::make_shared<Existe>(
            std::dynamic_pointer_cast<Variable>(variable->clone()),
            formula->clone()
        );
    }
};

// ---------------------
// LITERALES Y CLAUSULAS
// ---------------------
class Literal {
public:
    std::shared_ptr<Predicado> predicado;
    bool negado;

    Literal(std::shared_ptr<Predicado> pred, bool neg = false)
        : predicado(pred), negado(neg) {}

    std::string toString() const {
        return negado ? "~" + predicado->toString() : predicado->toString();
    }

    Literal complemento() const {
        return Literal(predicado, !negado);
    }
};

class Clausula {
public:
    std::vector<Literal> literales;

    Clausula(const std::vector<Literal>& lits) : literales(lits) {}

    std::string toString() const {
        if (literales.empty()) return "[]";
        std::string result;
        for (size_t i = 0; i < literales.size(); ++i) {
            result += literales[i].toString();
            if (i < literales.size() - 1) result += " | ";
        }
        return result;
    }

    bool operator==(const Clausula& other) const {
        if (literales.size() != other.literales.size()) return false;
        return toString() == other.toString();
    }
};

#endif //LOGICA_H
