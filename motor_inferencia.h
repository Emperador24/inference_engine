//
// Created by Samuel Emperador on 10/4/25.
//

#ifndef MOTOR_INFERENCIA_H
#define MOTOR_INFERENCIA_H


#include "logica.h"
#include "clausificacion.h"
#include <set>
#include <unordered_set>

class BaseConocimiento {
public:
    std::vector<Clausula> clausulas;
    int contador_vars;

    BaseConocimiento() : contador_vars(0) {}

    void agregarClausula(const Clausula& clausula);
    void agregarFormula(std::shared_ptr<Formula> formula, Clausificacion& clausificador);
};

class MotorInferencia {
private:
    bool ocurreEn(std::shared_ptr<Variable> var, std::shared_ptr<Termino> termino);
    std::shared_ptr<Termino> aplicarSustitucion(std::shared_ptr<Termino> termino,
                                                std::map<std::string, std::shared_ptr<Termino>>& sust);

public:
    BaseConocimiento base_conocimiento;
    Clausificacion clausificador;

    MotorInferencia() {}

    std::vector<std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>>
        negarConsulta(std::shared_ptr<Formula> consulta);

    std::map<std::string, std::shared_ptr<Termino>>*
        unificar(std::shared_ptr<Termino> t1, std::shared_ptr<Termino> t2,
                std::map<std::string, std::shared_ptr<Termino>>* sust = nullptr);

    std::map<std::string, std::shared_ptr<Termino>>*
        unificarPredicados(std::shared_ptr<Predicado> p1, std::shared_ptr<Predicado> p2,
                          std::map<std::string, std::shared_ptr<Termino>>* sust = nullptr);

    std::vector<Clausula> resolverClausulas(const Clausula& c1, const Clausula& c2);
    bool probarPorRefutacion(std::shared_ptr<Formula> consulta, int max_iteraciones = 1000);
};

#endif //MOTOR_INFERENCIA_H
