//
// Created by Samuel Emperador on 10/4/25.
//



#include "motor_inferencia.h"

void BaseConocimiento::agregarClausula(const Clausula& clausula) {
    clausulas.push_back(clausula);
    std::cout << "Agregada clausula: " << clausula.toString() << std::endl;
}

void BaseConocimiento::agregarFormula(std::shared_ptr<Formula> formula,
                                     Clausificacion& clausificador) {
    std::cout << "\nAgregando formula a la base de conocimiento: "
              << formula->toString() << std::endl;
    auto nuevas_clausulas = clausificador.convertirAClausulas(formula);
    std::cout << "Clausulas generadas: " << nuevas_clausulas.size() << std::endl;

    for (const auto& literales : nuevas_clausulas) {
        try {
            std::vector<Literal> lits;
            for (const auto& lit : literales) {
                lits.push_back(Literal(lit.second, lit.first == "~"));
            }
            Clausula clausula(lits);
            clausulas.push_back(clausula);
            std::cout << "  Agregada: " << clausula.toString() << std::endl;
        } catch (const std::exception& e) {
            std::cout << "  [ERROR] No se pudo crear clausula: " << e.what() << std::endl;
        }
    }
}

std::vector<std::vector<std::pair<std::string, std::shared_ptr<Predicado>>>>
MotorInferencia::negarConsulta(std::shared_ptr<Formula> consulta) {
    auto negacion = std::make_shared<Negacion>(consulta);
    return clausificador.convertirAClausulas(negacion);
}

bool MotorInferencia::ocurreEn(std::shared_ptr<Variable> var,
                               std::shared_ptr<Termino> termino) {
    if (auto v = std::dynamic_pointer_cast<Variable>(termino)) {
        return var->nombre == v->nombre;
    }
    else if (auto func = std::dynamic_pointer_cast<Funcion>(termino)) {
        for (const auto& arg : func->argumentos) {
            if (ocurreEn(var, arg)) return true;
        }
    }
    return false;
}

std::map<std::string, std::shared_ptr<Termino>>*
MotorInferencia::unificar(std::shared_ptr<Termino> t1,
                         std::shared_ptr<Termino> t2,
                         std::map<std::string, std::shared_ptr<Termino>>* sust) {
    if (sust == nullptr) {
        sust = new std::map<std::string, std::shared_ptr<Termino>>();
    }

    if (t1->toString() == t2->toString()) {
        return sust;
    }

    if (auto v1 = std::dynamic_pointer_cast<Variable>(t1)) {
        if (sust->find(v1->nombre) != sust->end()) {
            return unificar((*sust)[v1->nombre], t2, sust);
        }
        else if (auto v2 = std::dynamic_pointer_cast<Variable>(t2)) {
            if (sust->find(v2->nombre) != sust->end()) {
                return unificar(t1, (*sust)[v2->nombre], sust);
            }
        }
        if (ocurreEn(v1, t2)) {
            delete sust;
            return nullptr;
        }
        (*sust)[v1->nombre] = t2;
        return sust;
    }

    if (auto v2 = std::dynamic_pointer_cast<Variable>(t2)) {
        return unificar(t2, t1, sust);
    }

    delete sust;
    return nullptr;
}

std::map<std::string, std::shared_ptr<Termino>>*
MotorInferencia::unificarPredicados(std::shared_ptr<Predicado> p1,
                                   std::shared_ptr<Predicado> p2,
                                   std::map<std::string, std::shared_ptr<Termino>>* sust) {
    if (sust == nullptr) {
        sust = new std::map<std::string, std::shared_ptr<Termino>>();
    }

    if (p1->nombre != p2->nombre) {
        delete sust;
        return nullptr;
    }

    if (p1->argumentos.size() != p2->argumentos.size()) {
        delete sust;
        return nullptr;
    }

    for (size_t i = 0; i < p1->argumentos.size(); ++i) {
        sust = unificar(p1->argumentos[i], p2->argumentos[i], sust);
        if (sust == nullptr) return nullptr;
    }

    return sust;
}

std::shared_ptr<Termino> MotorInferencia::aplicarSustitucion(
    std::shared_ptr<Termino> termino,
    std::map<std::string, std::shared_ptr<Termino>>& sust) {

    if (auto var = std::dynamic_pointer_cast<Variable>(termino)) {
        if (sust.find(var->nombre) != sust.end()) {
            return sust[var->nombre];
        }
    }
    else if (auto func = std::dynamic_pointer_cast<Funcion>(termino)) {
        std::vector<std::shared_ptr<Termino>> nuevos_args;
        for (const auto& arg : func->argumentos) {
            nuevos_args.push_back(aplicarSustitucion(arg, sust));
        }
        return std::make_shared<Funcion>(func->nombre, nuevos_args);
    }
    return termino;
}

std::vector<Clausula> MotorInferencia::resolverClausulas(const Clausula& c1,
                                                         const Clausula& c2) {
    std::vector<Clausula> resolventes;

    for (const auto& lit1 : c1.literales) {
        for (const auto& lit2 : c2.literales) {
            if (lit1.negado != lit2.negado) {
                auto sust = unificarPredicados(lit1.predicado, lit2.predicado);
                if (sust != nullptr) {
                    std::vector<Literal> nuevos_literales;

                    for (const auto& lit : c1.literales) {
                        if (lit.predicado->toString() != lit1.predicado->toString() ||
                            lit.negado != lit1.negado) {
                            std::vector<std::shared_ptr<Termino>> nuevos_args;
                            for (const auto& arg : lit.predicado->argumentos) {
                                nuevos_args.push_back(aplicarSustitucion(arg, *sust));
                            }
                            auto nuevo_pred = std::make_shared<Predicado>(
                                lit.predicado->nombre, nuevos_args);
                            nuevos_literales.push_back(Literal(nuevo_pred, lit.negado));
                        }
                    }

                    for (const auto& lit : c2.literales) {
                        if (lit.predicado->toString() != lit2.predicado->toString() ||
                            lit.negado != lit2.negado) {
                            std::vector<std::shared_ptr<Termino>> nuevos_args;
                            for (const auto& arg : lit.predicado->argumentos) {
                                nuevos_args.push_back(aplicarSustitucion(arg, *sust));
                            }
                            auto nuevo_pred = std::make_shared<Predicado>(
                                lit.predicado->nombre, nuevos_args);
                            nuevos_literales.push_back(Literal(nuevo_pred, lit.negado));
                        }
                    }

                    if (nuevos_literales.empty()) {
                        delete sust;
                        return {Clausula({})};
                    }
                    resolventes.push_back(Clausula(nuevos_literales));
                    delete sust;
                }
            }
        }
    }

    return resolventes;
}

bool MotorInferencia::probarPorRefutacion(std::shared_ptr<Formula> consulta,
                                          int max_iteraciones) {
    std::cout << "\n========================================" << std::endl;
    std::cout << "INICIANDO PRUEBA POR REFUTACION" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Consulta: " << consulta->toString() << std::endl;
    std::cout << "Base de conocimiento: " << base_conocimiento.clausulas.size()
              << " clausulas" << std::endl;

    // Mostrar base de conocimiento inicial
    std::cout << "\n--- BASE DE CONOCIMIENTO INICIAL ---" << std::endl;
    for (size_t i = 0; i < base_conocimiento.clausulas.size(); ++i) {
        std::cout << "  C" << (i+1) << ": " << base_conocimiento.clausulas[i].toString() << std::endl;
    }

    auto clausulas_negadas = negarConsulta(consulta);
    std::vector<Clausula> clausulas_base = base_conocimiento.clausulas;
    std::vector<Clausula> clausulas_soporte; // Set-of-Support: clausulas derivadas de la negación

    std::cout << "\n--- NEGACION DE LA CONSULTA ---" << std::endl;
    for (const auto& literales : clausulas_negadas) {
        std::vector<Literal> lits;
        for (const auto& lit : literales) {
            lits.push_back(Literal(lit.second, lit.first == "~"));
        }
        Clausula clausula(lits);
        clausulas_soporte.push_back(clausula);
        std::cout << "  C" << (clausulas_base.size() + clausulas_soporte.size())
                  << ": " << clausula.toString() << std::endl;
    }

    int iteracion = 0;
    int num_resolvente = clausulas_base.size() + clausulas_soporte.size() + 1;

    std::cout << "\n========================================" << std::endl;
    std::cout << "PROCESO DE RESOLUCION (Estrategia Set-of-Support)" << std::endl;
    std::cout << "========================================" << std::endl;

    while (iteracion < max_iteraciones) {
        iteracion++;
        std::cout << "\n--- ITERACION " << iteracion << " ---" << std::endl;
        std::cout << "Clausulas en soporte: " << clausulas_soporte.size() << std::endl;

        std::vector<Clausula> clausulas_nuevas;
        bool encontro_vacia = false;

        // ESTRATEGIA 1: Priorizar las cláusulas más recientes del soporte
        // Procesamos en orden inverso para usar primero las más nuevas
        for (int i = clausulas_soporte.size() - 1; i >= 0 && !encontro_vacia; --i) {
            // ESTRATEGIA 2: Resolver con todas las cláusulas de la base
            for (size_t j = 0; j < clausulas_base.size() && !encontro_vacia; ++j) {
                auto resolventes = resolverClausulas(clausulas_soporte[i], clausulas_base[j]);

                for (const auto& resolvente : resolventes) {
                    // ¡Cláusula vacía encontrada!
                    if (resolvente.literales.empty()) {
                        std::cout << "\n**************************************" << std::endl;
                        std::cout << "CLAUSULA VACIA ENCONTRADA!" << std::endl;
                        std::cout << "**************************************" << std::endl;
                        std::cout << "Resolucion entre:" << std::endl;
                        std::cout << "  Soporte[" << i << "]: " << clausulas_soporte[i].toString() << std::endl;
                        std::cout << "  Base[" << j << "]: " << clausulas_base[j].toString() << std::endl;
                        std::cout << "Resultado: []" << std::endl;
                        std::cout << "\nCONCLUSION: La consulta es VERDADERA" << std::endl;
                        std::cout << "**************************************" << std::endl;
                        return true;
                    }

                    // Verificar si la cláusula ya existe
                    bool existe = false;
                    for (const auto& c : clausulas_base) {
                        if (c == resolvente) {
                            existe = true;
                            break;
                        }
                    }
                    if (!existe) {
                        for (const auto& c : clausulas_soporte) {
                            if (c == resolvente) {
                                existe = true;
                                break;
                            }
                        }
                    }
                    if (!existe) {
                        for (const auto& c : clausulas_nuevas) {
                            if (c == resolvente) {
                                existe = true;
                                break;
                            }
                        }
                    }

                    if (!existe) {
                        std::cout << "\nResolvente: C" << num_resolvente << ": "
                                  << resolvente.toString() << std::endl;
                        clausulas_nuevas.push_back(resolvente);
                        num_resolvente++;
                    }
                }
            }

            // ESTRATEGIA 3: También resolver entre cláusulas del soporte
            for (size_t j = i + 1; j < clausulas_soporte.size() && !encontro_vacia; ++j) {
                auto resolventes = resolverClausulas(clausulas_soporte[i], clausulas_soporte[j]);

                for (const auto& resolvente : resolventes) {
                    if (resolvente.literales.empty()) {
                        std::cout << "\n**************************************" << std::endl;
                        std::cout << "CLAUSULA VACIA ENCONTRADA!" << std::endl;
                        std::cout << "**************************************" << std::endl;
                        std::cout << "Resolucion entre:" << std::endl;
                        std::cout << "  Soporte[" << i << "]: " << clausulas_soporte[i].toString() << std::endl;
                        std::cout << "  Soporte[" << j << "]: " << clausulas_soporte[j].toString() << std::endl;
                        std::cout << "Resultado: []" << std::endl;
                        std::cout << "\nCONCLUSION: La consulta es VERDADERA" << std::endl;
                        std::cout << "**************************************" << std::endl;
                        return true;
                    }

                    bool existe = false;
                    for (const auto& c : clausulas_base) {
                        if (c == resolvente) {
                            existe = true;
                            break;
                        }
                    }
                    if (!existe) {
                        for (const auto& c : clausulas_soporte) {
                            if (c == resolvente) {
                                existe = true;
                                break;
                            }
                        }
                    }
                    if (!existe) {
                        for (const auto& c : clausulas_nuevas) {
                            if (c == resolvente) {
                                existe = true;
                                break;
                            }
                        }
                    }

                    if (!existe) {
                        std::cout << "\nResolvente: C" << num_resolvente << ": "
                                  << resolvente.toString() << std::endl;
                        clausulas_nuevas.push_back(resolvente);
                        num_resolvente++;
                    }
                }
            }
        }

        if (clausulas_nuevas.empty()) {
            std::cout << "\nNo se generaron nuevas clausulas." << std::endl;
            std::cout << "\n**************************************" << std::endl;
            std::cout << "CONCLUSION: La consulta es FALSA" << std::endl;
            std::cout << "No se puede derivar contradiccion" << std::endl;
            std::cout << "**************************************" << std::endl;
            return false;
        }

        std::cout << "\nNuevas clausulas generadas: " << clausulas_nuevas.size() << std::endl;

        // ESTRATEGIA 4: Las nuevas cláusulas se agregan al soporte para la siguiente iteración
        clausulas_soporte.insert(clausulas_soporte.end(),
                                clausulas_nuevas.begin(),
                                clausulas_nuevas.end());

        std::cout << "Total en soporte ahora: " << clausulas_soporte.size() << std::endl;
    }

    std::cout << "\n**************************************" << std::endl;
    std::cout << "LIMITE DE ITERACIONES ALCANZADO" << std::endl;
    std::cout << "La consulta no se pudo probar" << std::endl;
    std::cout << "**************************************" << std::endl;
    return false;
}