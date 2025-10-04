//
// Created by Samuel Emperador on 10/4/25.
//

#ifndef CLAUSIFICACION_H
#define CLAUSIFICACION_H


#include "logica.h"
#include <map>

class Clausificacion {
private:
    int contador;

public:
    Clausificacion() : contador(0) {}

    std::shared_ptr<Formula> eliminarImplicaciones(std::shared_ptr<Formula> formula);
    std::shared_ptr<Formula> moverNegaciones(std::shared_ptr<Formula> formula);
    std::shared_ptr<Formula> estandarizarVariables(std::shared_ptr<Formula> formula,
                                                   std::map<std::string, std::string>& mapping);
    std::shared_ptr<Formula> skolemizar(std::shared_ptr<Formula> formula,
                                       std::vector<std::string>& vars_universales);
    std::shared_ptr<Formula> eliminarCuantificadoresUniversales(std::shared_ptr<Formula> formula);
    std::shared_ptr<Formula> distribuirOr(std::shared_ptr<Formula> formula);

    std::shared_ptr<Termino> sustituirVariable(std::shared_ptr<Termino> termino,
                                               const std::string& nombre_var,
                                               std::shared_ptr<Termino> nuevo_valor);
    std::shared_ptr<Predicado> sustituirEnPredicado(std::shared_ptr<Predicado> pred,
                                                     const std::string& nombre_var,
                                                     std::shared_ptr<Termino> nuevo_valor);
    std::shared_ptr<Formula> sustituirEnFormula(std::shared_ptr<Formula> formula,
                                               const std::string& nombre_var,
                                               std::shared_ptr<Termino> nuevo_valor);

    std::vector<std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>>
        extraerClausulas(std::shared_ptr<Formula> formula);

    std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>
        extraerLiterales(std::shared_ptr<Formula> formula);

    std::vector<std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>>
        convertirAClausulas(std::shared_ptr<Formula> formula);
};

#endif //CLAUSIFICACION_H
