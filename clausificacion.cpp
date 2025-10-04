//
// Created by Samuel Emperador on 10/4/25.
//

#include "clausificacion.h"
#include <sstream>

std::shared_ptr<Formula> Clausificacion::eliminarImplicaciones(std::shared_ptr<Formula> formula) {
    if (auto imp = std::dynamic_pointer_cast<Implicacion>(formula)) {
        return std::make_shared<Disyuncion>(
            std::make_shared<Negacion>(eliminarImplicaciones(imp->antecedente)),
            eliminarImplicaciones(imp->consecuente)
        );
    }
    else if (auto conj = std::dynamic_pointer_cast<Conjuncion>(formula)) {
        return std::make_shared<Conjuncion>(
            eliminarImplicaciones(conj->izquierda),
            eliminarImplicaciones(conj->derecha)
        );
    }
    else if (auto disy = std::dynamic_pointer_cast<Disyuncion>(formula)) {
        return std::make_shared<Disyuncion>(
            eliminarImplicaciones(disy->izquierda),
            eliminarImplicaciones(disy->derecha)
        );
    }
    else if (auto neg = std::dynamic_pointer_cast<Negacion>(formula)) {
        return std::make_shared<Negacion>(eliminarImplicaciones(neg->operando));
    }
    else if (auto pt = std::dynamic_pointer_cast<ParaTodo>(formula)) {
        return std::make_shared<ParaTodo>(pt->variable, eliminarImplicaciones(pt->formula));
    }
    else if (auto ex = std::dynamic_pointer_cast<Existe>(formula)) {
        return std::make_shared<Existe>(ex->variable, eliminarImplicaciones(ex->formula));
    }
    return formula;
}

std::shared_ptr<Formula> Clausificacion::moverNegaciones(std::shared_ptr<Formula> formula) {
    if (auto neg = std::dynamic_pointer_cast<Negacion>(formula)) {
        auto sub = neg->operando;

        if (auto neg_interna = std::dynamic_pointer_cast<Negacion>(sub)) {
            return moverNegaciones(neg_interna->operando);
        }
        else if (auto conj = std::dynamic_pointer_cast<Conjuncion>(sub)) {
            return std::make_shared<Disyuncion>(
                moverNegaciones(std::make_shared<Negacion>(conj->izquierda)),
                moverNegaciones(std::make_shared<Negacion>(conj->derecha))
            );
        }
        else if (auto disy = std::dynamic_pointer_cast<Disyuncion>(sub)) {
            return std::make_shared<Conjuncion>(
                moverNegaciones(std::make_shared<Negacion>(disy->izquierda)),
                moverNegaciones(std::make_shared<Negacion>(disy->derecha))
            );
        }
        else if (auto pt = std::dynamic_pointer_cast<ParaTodo>(sub)) {
            return std::make_shared<Existe>(pt->variable,
                moverNegaciones(std::make_shared<Negacion>(pt->formula)));
        }
        else if (auto ex = std::dynamic_pointer_cast<Existe>(sub)) {
            return std::make_shared<ParaTodo>(ex->variable,
                moverNegaciones(std::make_shared<Negacion>(ex->formula)));
        }
        else {
            return std::make_shared<Negacion>(moverNegaciones(sub));
        }
    }
    else if (auto conj = std::dynamic_pointer_cast<Conjuncion>(formula)) {
        return std::make_shared<Conjuncion>(
            moverNegaciones(conj->izquierda),
            moverNegaciones(conj->derecha)
        );
    }
    else if (auto disy = std::dynamic_pointer_cast<Disyuncion>(formula)) {
        return std::make_shared<Disyuncion>(
            moverNegaciones(disy->izquierda),
            moverNegaciones(disy->derecha)
        );
    }
    else if (auto pt = std::dynamic_pointer_cast<ParaTodo>(formula)) {
        return std::make_shared<ParaTodo>(pt->variable, moverNegaciones(pt->formula));
    }
    else if (auto ex = std::dynamic_pointer_cast<Existe>(formula)) {
        return std::make_shared<Existe>(ex->variable, moverNegaciones(ex->formula));
    }
    return formula;
}

std::shared_ptr<Formula> Clausificacion::estandarizarVariables(
    std::shared_ptr<Formula> formula,
    std::map<std::string, std::string>& mapping) {

    if (auto pt = std::dynamic_pointer_cast<ParaTodo>(formula)) {
        std::string var_original = pt->variable->nombre;
        std::string nuevo_nombre = var_original + "_" + std::to_string(contador++);
        mapping[var_original] = nuevo_nombre;
        auto nueva_var = std::make_shared<Variable>(nuevo_nombre);
        auto nueva_formula = estandarizarVariables(pt->formula, mapping);
        mapping.erase(var_original);
        return std::make_shared<ParaTodo>(nueva_var, nueva_formula);
    }
    else if (auto ex = std::dynamic_pointer_cast<Existe>(formula)) {
        std::string var_original = ex->variable->nombre;
        std::string nuevo_nombre = var_original + "_" + std::to_string(contador++);
        mapping[var_original] = nuevo_nombre;
        auto nueva_var = std::make_shared<Variable>(nuevo_nombre);
        auto nueva_formula = estandarizarVariables(ex->formula, mapping);
        mapping.erase(var_original);
        return std::make_shared<Existe>(nueva_var, nueva_formula);
    }
    else if (auto pred_form = std::dynamic_pointer_cast<PredicadoFormula>(formula)) {
        std::vector<std::shared_ptr<Termino>> nuevos_args;
        for (const auto& arg : pred_form->predicado->argumentos) {
            if (auto var = std::dynamic_pointer_cast<Variable>(arg)) {
                if (mapping.find(var->nombre) != mapping.end()) {
                    nuevos_args.push_back(std::make_shared<Variable>(mapping[var->nombre]));
                } else {
                    nuevos_args.push_back(arg);
                }
            } else {
                nuevos_args.push_back(arg);
            }
        }
        return std::make_shared<PredicadoFormula>(
            std::make_shared<Predicado>(pred_form->predicado->nombre, nuevos_args)
        );
    }
    else if (auto neg = std::dynamic_pointer_cast<Negacion>(formula)) {
        return std::make_shared<Negacion>(estandarizarVariables(neg->operando, mapping));
    }
    else if (auto conj = std::dynamic_pointer_cast<Conjuncion>(formula)) {
        return std::make_shared<Conjuncion>(
            estandarizarVariables(conj->izquierda, mapping),
            estandarizarVariables(conj->derecha, mapping)
        );
    }
    else if (auto disy = std::dynamic_pointer_cast<Disyuncion>(formula)) {
        return std::make_shared<Disyuncion>(
            estandarizarVariables(disy->izquierda, mapping),
            estandarizarVariables(disy->derecha, mapping)
        );
    }
    return formula;
}

std::shared_ptr<Termino> Clausificacion::sustituirVariable(
    std::shared_ptr<Termino> termino,
    const std::string& nombre_var,
    std::shared_ptr<Termino> nuevo_valor) {

    if (auto var = std::dynamic_pointer_cast<Variable>(termino)) {
        if (var->nombre == nombre_var) {
            return nuevo_valor;
        }
    }
    else if (auto func = std::dynamic_pointer_cast<Funcion>(termino)) {
        std::vector<std::shared_ptr<Termino>> nuevos_args;
        for (const auto& arg : func->argumentos) {
            nuevos_args.push_back(sustituirVariable(arg, nombre_var, nuevo_valor));
        }
        return std::make_shared<Funcion>(func->nombre, nuevos_args);
    }
    return termino;
}

std::shared_ptr<Predicado> Clausificacion::sustituirEnPredicado(
    std::shared_ptr<Predicado> pred,
    const std::string& nombre_var,
    std::shared_ptr<Termino> nuevo_valor) {

    std::vector<std::shared_ptr<Termino>> nuevos_args;
    for (const auto& arg : pred->argumentos) {
        nuevos_args.push_back(sustituirVariable(arg, nombre_var, nuevo_valor));
    }
    return std::make_shared<Predicado>(pred->nombre, nuevos_args);
}

std::shared_ptr<Formula> Clausificacion::sustituirEnFormula(
    std::shared_ptr<Formula> formula,
    const std::string& nombre_var,
    std::shared_ptr<Termino> nuevo_valor) {

    if (auto pred_form = std::dynamic_pointer_cast<PredicadoFormula>(formula)) {
        return std::make_shared<PredicadoFormula>(
            sustituirEnPredicado(pred_form->predicado, nombre_var, nuevo_valor)
        );
    }
    else if (auto conj = std::dynamic_pointer_cast<Conjuncion>(formula)) {
        return std::make_shared<Conjuncion>(
            sustituirEnFormula(conj->izquierda, nombre_var, nuevo_valor),
            sustituirEnFormula(conj->derecha, nombre_var, nuevo_valor)
        );
    }
    else if (auto disy = std::dynamic_pointer_cast<Disyuncion>(formula)) {
        return std::make_shared<Disyuncion>(
            sustituirEnFormula(disy->izquierda, nombre_var, nuevo_valor),
            sustituirEnFormula(disy->derecha, nombre_var, nuevo_valor)
        );
    }
    else if (auto neg = std::dynamic_pointer_cast<Negacion>(formula)) {
        return std::make_shared<Negacion>(
            sustituirEnFormula(neg->operando, nombre_var, nuevo_valor)
        );
    }
    return formula;
}

std::shared_ptr<Formula> Clausificacion::skolemizar(
    std::shared_ptr<Formula> formula,
    std::vector<std::string>& vars_universales) {

    if (auto pt = std::dynamic_pointer_cast<ParaTodo>(formula)) {
        vars_universales.push_back(pt->variable->nombre);
        auto resultado = std::make_shared<ParaTodo>(pt->variable,
            skolemizar(pt->formula, vars_universales));
        vars_universales.pop_back();
        return resultado;
    }
    else if (auto ex = std::dynamic_pointer_cast<Existe>(formula)) {
        std::shared_ptr<Termino> skolem_term;
        if (!vars_universales.empty()) {
            std::vector<std::shared_ptr<Termino>> argumentos;
            for (const auto& v : vars_universales) {
                argumentos.push_back(std::make_shared<Variable>(v));
            }
            skolem_term = std::make_shared<Funcion>("f" + std::to_string(contador++), argumentos);
        } else {
            skolem_term = std::make_shared<Constante>("c" + std::to_string(contador++));
        }
        return sustituirEnFormula(ex->formula, ex->variable->nombre, skolem_term);
    }
    else if (auto conj = std::dynamic_pointer_cast<Conjuncion>(formula)) {
        return std::make_shared<Conjuncion>(
            skolemizar(conj->izquierda, vars_universales),
            skolemizar(conj->derecha, vars_universales)
        );
    }
    else if (auto disy = std::dynamic_pointer_cast<Disyuncion>(formula)) {
        return std::make_shared<Disyuncion>(
            skolemizar(disy->izquierda, vars_universales),
            skolemizar(disy->derecha, vars_universales)
        );
    }
    else if (auto neg = std::dynamic_pointer_cast<Negacion>(formula)) {
        return std::make_shared<Negacion>(skolemizar(neg->operando, vars_universales));
    }
    return formula;
}

std::shared_ptr<Formula> Clausificacion::eliminarCuantificadoresUniversales(
    std::shared_ptr<Formula> formula) {

    if (auto pt = std::dynamic_pointer_cast<ParaTodo>(formula)) {
        return eliminarCuantificadoresUniversales(pt->formula);
    }
    else if (auto conj = std::dynamic_pointer_cast<Conjuncion>(formula)) {
        return std::make_shared<Conjuncion>(
            eliminarCuantificadoresUniversales(conj->izquierda),
            eliminarCuantificadoresUniversales(conj->derecha)
        );
    }
    else if (auto disy = std::dynamic_pointer_cast<Disyuncion>(formula)) {
        return std::make_shared<Disyuncion>(
            eliminarCuantificadoresUniversales(disy->izquierda),
            eliminarCuantificadoresUniversales(disy->derecha)
        );
    }
    else if (auto neg = std::dynamic_pointer_cast<Negacion>(formula)) {
        return std::make_shared<Negacion>(
            eliminarCuantificadoresUniversales(neg->operando)
        );
    }
    return formula;
}

std::shared_ptr<Formula> Clausificacion::distribuirOr(std::shared_ptr<Formula> formula) {
    if (auto disy = std::dynamic_pointer_cast<Disyuncion>(formula)) {
        auto A = distribuirOr(disy->izquierda);
        auto B = distribuirOr(disy->derecha);

        if (auto A_conj = std::dynamic_pointer_cast<Conjuncion>(A)) {
            return std::make_shared<Conjuncion>(
                distribuirOr(std::make_shared<Disyuncion>(A_conj->izquierda, B)),
                distribuirOr(std::make_shared<Disyuncion>(A_conj->derecha, B))
            );
        }
        else if (auto B_conj = std::dynamic_pointer_cast<Conjuncion>(B)) {
            return std::make_shared<Conjuncion>(
                distribuirOr(std::make_shared<Disyuncion>(A, B_conj->izquierda)),
                distribuirOr(std::make_shared<Disyuncion>(A, B_conj->derecha))
            );
        }
        else {
            return std::make_shared<Disyuncion>(A, B);
        }
    }
    else if (auto conj = std::dynamic_pointer_cast<Conjuncion>(formula)) {
        return std::make_shared<Conjuncion>(
            distribuirOr(conj->izquierda),
            distribuirOr(conj->derecha)
        );
    }
    return formula;
}

std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>
Clausificacion::extraerLiterales(std::shared_ptr<Formula> formula) {
    std::vector<std::pair<std::string, std::shared_ptr<Predicado>>> literales;

    if (auto disy = std::dynamic_pointer_cast<Disyuncion>(formula)) {
        auto izq = extraerLiterales(disy->izquierda);
        auto der = extraerLiterales(disy->derecha);
        literales.insert(literales.end(), izq.begin(), izq.end());
        literales.insert(literales.end(), der.begin(), der.end());
    }
    else if (auto neg = std::dynamic_pointer_cast<Negacion>(formula)) {
        if (auto pred_form = std::dynamic_pointer_cast<PredicadoFormula>(neg->operando)) {
            literales.push_back({"~", pred_form->predicado});
        }
    }
    else if (auto pred_form = std::dynamic_pointer_cast<PredicadoFormula>(formula)) {
        literales.push_back({"", pred_form->predicado});
    }

    return literales;
}

std::vector<std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>>
Clausificacion::extraerClausulas(std::shared_ptr<Formula> formula) {
    std::vector<std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>> clausulas;

    if (auto conj = std::dynamic_pointer_cast<Conjuncion>(formula)) {
        auto izq = extraerClausulas(conj->izquierda);
        auto der = extraerClausulas(conj->derecha);
        clausulas.insert(clausulas.end(), izq.begin(), izq.end());
        clausulas.insert(clausulas.end(), der.begin(), der.end());
    }
    else {
        clausulas.push_back(extraerLiterales(formula));
    }

    return clausulas;
}

std::vector<std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>>
Clausificacion::convertirAClausulas(std::shared_ptr<Formula> formula) {
    auto f = eliminarImplicaciones(formula);
    f = moverNegaciones(f);
    std::map<std::string, std::string> mapping;
    f = estandarizarVariables(f, mapping);
    std::vector<std::string> vars_univ;
    f = skolemizar(f, vars_univ);
    f = eliminarCuantificadoresUniversales(f);
    f = distribuirOr(f);
    return extraerClausulas(f);
}