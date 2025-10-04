//
// Created by Samuel Emperador on 10/4/25.
//

#include "motor_inferencia.h"
#include <iostream>

using namespace std;

void mostrarMenu() {
    cout << "\n===================================\n";
    cout << "  MOTOR DE INFERENCIA LOGICA\n";
    cout << "===================================\n";
    cout << "1. Agregar hecho simple\n";
    cout << "2. Agregar regla (implicacion)\n";
    cout << "3. Ver base de conocimiento\n";
    cout << "4. Realizar consulta\n";
    cout << "5. Cargar ejemplos\n";
    cout << "6. Cargar Caso West\n";
    cout << "7. Limpiar base\n";
    cout << "0. Salir\n";
    cout << "===================================\n";
    cout << "Opcion: ";
}

void agregarHecho(MotorInferencia& motor) {
    cout << "\n--- AGREGAR HECHO ---\n";
    cout << "Nombre del predicado: ";
    string nombre;
    cin >> nombre;

    cout << "Numero de argumentos: ";
    int n;
    cin >> n;

    vector<shared_ptr<Termino>> args;
    for (int i = 0; i < n; i++) {
        cout << "Argumento " << (i+1) << ": ";
        string arg;
        cin >> arg;
        cout << "Es variable? (s/n): ";
        char tipo;
        cin >> tipo;

        if (tipo == 's' || tipo == 'S') {
            args.push_back(make_shared<Variable>(arg));
        } else {
            args.push_back(make_shared<Constante>(arg));
        }
    }

    auto pred = make_shared<Predicado>(nombre, args);
    auto formula = make_shared<PredicadoFormula>(pred);
    motor.base_conocimiento.agregarFormula(formula, motor.clausificador);

    cout << "Hecho agregado!\n";
}

void agregarRegla(MotorInferencia& motor) {
    cout << "\n--- AGREGAR REGLA ---\n";
    cout << "Formato: Antecedente -> Consecuente\n";

    cout << "\nANTECEDENTE:\n";
    cout << "Predicado: ";
    string ant_nombre;
    cin >> ant_nombre;

    cout << "Numero de argumentos: ";
    int ant_n;
    cin >> ant_n;

    vector<shared_ptr<Termino>> ant_args;
    for (int i = 0; i < ant_n; i++) {
        cout << "Argumento " << (i+1) << ": ";
        string arg;
        cin >> arg;
        cout << "Es variable? (s/n): ";
        char tipo;
        cin >> tipo;

        if (tipo == 's' || tipo == 'S') {
            ant_args.push_back(make_shared<Variable>(arg));
        } else {
            ant_args.push_back(make_shared<Constante>(arg));
        }
    }

    cout << "\nCONSECUENTE:\n";
    cout << "Predicado: ";
    string cons_nombre;
    cin >> cons_nombre;

    cout << "Numero de argumentos: ";
    int cons_n;
    cin >> cons_n;

    vector<shared_ptr<Termino>> cons_args;
    for (int i = 0; i < cons_n; i++) {
        cout << "Argumento " << (i+1) << ": ";
        string arg;
        cin >> arg;
        cout << "Es variable? (s/n): ";
        char tipo;
        cin >> tipo;

        if (tipo == 's' || tipo == 'S') {
            cons_args.push_back(make_shared<Variable>(arg));
        } else {
            cons_args.push_back(make_shared<Constante>(arg));
        }
    }

    auto ant = make_shared<PredicadoFormula>(make_shared<Predicado>(ant_nombre, ant_args));
    auto cons = make_shared<PredicadoFormula>(make_shared<Predicado>(cons_nombre, cons_args));

    cout << "\nCuantificar variables? (s/n): ";
    char cuant;
    cin >> cuant;

    shared_ptr<Formula> formula = make_shared<Implicacion>(ant, cons);

    if (cuant == 's' || cuant == 'S') {
        cout << "Variables a cuantificar (separadas por espacio): ";
        cin.ignore();
        string linea;
        getline(cin, linea);

        size_t pos = 0;
        while (pos < linea.length()) {
            size_t siguiente = linea.find(' ', pos);
            if (siguiente == string::npos) siguiente = linea.length();
            string var = linea.substr(pos, siguiente - pos);
            if (!var.empty()) {
                formula = make_shared<ParaTodo>(make_shared<Variable>(var), formula);
            }
            pos = siguiente + 1;
        }
    }

    motor.base_conocimiento.agregarFormula(formula, motor.clausificador);
    cout << "Regla agregada!\n";
}

void verBase(MotorInferencia& motor) {
    cout << "\n--- BASE DE CONOCIMIENTO ---\n";
    if (motor.base_conocimiento.clausulas.empty()) {
        cout << "(vacia)\n";
        return;
    }

    cout << "Total: " << motor.base_conocimiento.clausulas.size() << " clausulas\n\n";
    for (size_t i = 0; i < motor.base_conocimiento.clausulas.size(); i++) {
        cout << "[" << (i+1) << "] " << motor.base_conocimiento.clausulas[i].toString() << "\n";
    }
}

void hacerConsulta(MotorInferencia& motor) {
    cout << "\n--- CONSULTA ---\n";
    cout << "Predicado: ";
    string nombre;
    cin >> nombre;

    cout << "Numero de argumentos: ";
    int n;
    cin >> n;

    vector<shared_ptr<Termino>> args;
    for (int i = 0; i < n; i++) {
        cout << "Argumento " << (i+1) << ": ";
        string arg;
        cin >> arg;
        cout << "Es variable? (s/n): ";
        char tipo;
        cin >> tipo;

        if (tipo == 's' || tipo == 'S') {
            args.push_back(make_shared<Variable>(arg));
        } else {
            args.push_back(make_shared<Constante>(arg));
        }
    }

    auto pred = make_shared<Predicado>(nombre, args);
    auto consulta = make_shared<PredicadoFormula>(pred);

    cout << "\nConsulta: " << consulta->toString() << "\n";
    cout << "Probando...\n";

    bool resultado = motor.probarPorRefutacion(consulta);

    cout << "\n===================================\n";
    if (resultado) {
        cout << "  RESULTADO: VERDADERO\n";
        cout << "  La consulta se puede probar\n";
    } else {
        cout << "  RESULTADO: FALSO\n";
        cout << "  La consulta NO se puede probar\n";
    }
    cout << "===================================\n";
}

void cargarEjemplos(MotorInferencia& motor) {
    cout << "\n--- EJEMPLOS ---\n";
    cout << "1. Socrates es mortal\n";
    cout << "2. Relaciones familiares\n";
    cout << "3. Animales\n";
    cout << "4. Problema de Americano/Armas/Criminal\n";
    cout << "Seleccione: ";

    int op;
    cin >> op;

    if (op == 1) {
        auto socrates = make_shared<Constante>("socrates");
        auto pred = make_shared<Predicado>("Humano", vector<shared_ptr<Termino>>{socrates});
        motor.base_conocimiento.agregarFormula(make_shared<PredicadoFormula>(pred), motor.clausificador);

        auto x = make_shared<Variable>("x");
        auto h = make_shared<Predicado>("Humano", vector<shared_ptr<Termino>>{x});
        auto m = make_shared<Predicado>("Mortal", vector<shared_ptr<Termino>>{x});
        auto regla = make_shared<ParaTodo>(x, make_shared<Implicacion>(
            make_shared<PredicadoFormula>(h),
            make_shared<PredicadoFormula>(m)
        ));
        motor.base_conocimiento.agregarFormula(regla, motor.clausificador);

        cout << "Ejemplo cargado. Consulte: Mortal(socrates)\n";
    }
    else if (op == 2) {
        auto juan = make_shared<Constante>("juan");
        auto maria = make_shared<Constante>("maria");
        auto pred = make_shared<Predicado>("Padre", vector<shared_ptr<Termino>>{juan, maria});
        motor.base_conocimiento.agregarFormula(make_shared<PredicadoFormula>(pred), motor.clausificador);

        auto x = make_shared<Variable>("x");
        auto y = make_shared<Variable>("y");
        auto p = make_shared<Predicado>("Padre", vector<shared_ptr<Termino>>{x, y});
        auto a = make_shared<Predicado>("Ancestro", vector<shared_ptr<Termino>>{x, y});
        auto regla = make_shared<ParaTodo>(x, make_shared<ParaTodo>(y, make_shared<Implicacion>(
            make_shared<PredicadoFormula>(p),
            make_shared<PredicadoFormula>(a)
        )));
        motor.base_conocimiento.agregarFormula(regla, motor.clausificador);

        cout << "Ejemplo cargado. Consulte: Ancestro(juan, maria)\n";
    }
    else if (op == 3) {
        auto tweety = make_shared<Constante>("tweety");
        auto pred = make_shared<Predicado>("Pajaro", vector<shared_ptr<Termino>>{tweety});
        motor.base_conocimiento.agregarFormula(make_shared<PredicadoFormula>(pred), motor.clausificador);

        auto x = make_shared<Variable>("x");
        auto p = make_shared<Predicado>("Pajaro", vector<shared_ptr<Termino>>{x});
        auto v = make_shared<Predicado>("Vuela", vector<shared_ptr<Termino>>{x});
        auto regla = make_shared<ParaTodo>(x, make_shared<Implicacion>(
            make_shared<PredicadoFormula>(p),
            make_shared<PredicadoFormula>(v)
        ));
        motor.base_conocimiento.agregarFormula(regla, motor.clausificador);

        cout << "Ejemplo cargado. Consulte: Vuela(tweety)\n";
    }else {
        cout << "Opcion invalida\n";
    }
}

void cargarCasoWest(MotorInferencia& motor) {
        // Problema Americano/Armas/Criminal
        cout << "\nCargando problema de Americano/Armas/Criminal...\n";

        // Hechos base (clausulas 5 y 6):
        // Tiene(Nono, M1)
        auto nono = make_shared<Constante>("Nono");
        auto m1 = make_shared<Constante>("M1");
        auto west = make_shared<Constante>("West");
        auto america = make_shared<Constante>("America");

        auto tiene_nono_m1 = make_shared<Predicado>("Tiene",
            vector<shared_ptr<Termino>>{nono, m1});
        motor.base_conocimiento.agregarFormula(
            make_shared<PredicadoFormula>(tiene_nono_m1),
            motor.clausificador);

        // Misil(M1)
        auto misil_m1 = make_shared<Predicado>("Misil",
            vector<shared_ptr<Termino>>{m1});
        motor.base_conocimiento.agregarFormula(
            make_shared<PredicadoFormula>(misil_m1),
            motor.clausificador);

        // Americano(West)
        auto americano_west = make_shared<Predicado>("Americano",
            vector<shared_ptr<Termino>>{west});
        motor.base_conocimiento.agregarFormula(
            make_shared<PredicadoFormula>(americano_west),
            motor.clausificador);

        // Enemigo(Nono, America)
        auto enemigo_nono_america = make_shared<Predicado>("Enemigo",
            vector<shared_ptr<Termino>>{nono, america});
        motor.base_conocimiento.agregarFormula(
            make_shared<PredicadoFormula>(enemigo_nono_america),
            motor.clausificador);

        // Reglas (clausulas 1-4):
        // Clausula 1: ~Americano(x) | ~Arma(y) | ~Vende(x,y,z) | ~Hostil(z) | Criminal(x)
        auto x = make_shared<Variable>("x");
        auto y = make_shared<Variable>("y");
        auto z = make_shared<Variable>("z");

        auto americano_x = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Americano", vector<shared_ptr<Termino>>{x}));
        auto arma_y = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Arma", vector<shared_ptr<Termino>>{y}));
        auto vende_xyz = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Vende", vector<shared_ptr<Termino>>{x, y, z}));
        auto hostil_z = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Hostil", vector<shared_ptr<Termino>>{z}));
        auto criminal_x = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Criminal", vector<shared_ptr<Termino>>{x}));

        // (~Americano(x) | ~Arma(y) | ~Vende(x,y,z) | ~Hostil(z) | Criminal(x))
        auto regla1 = make_shared<ParaTodo>(x, make_shared<ParaTodo>(y, make_shared<ParaTodo>(z,
            make_shared<Disyuncion>(
                make_shared<Disyuncion>(
                    make_shared<Disyuncion>(
                        make_shared<Disyuncion>(
                            make_shared<Negacion>(americano_x),
                            make_shared<Negacion>(arma_y)),
                        make_shared<Negacion>(vende_xyz)),
                    make_shared<Negacion>(hostil_z)),
                criminal_x)
        )));
        motor.base_conocimiento.agregarFormula(regla1, motor.clausificador);

        // Clausula 2: ~Misil(x) | ~Tiene(Nono, x) | Vende(West, x, Nono)
        auto misil_x = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Misil", vector<shared_ptr<Termino>>{x}));
        auto tiene_nono_x = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Tiene", vector<shared_ptr<Termino>>{nono, x}));
        auto vende_west_x_nono = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Vende", vector<shared_ptr<Termino>>{west, x, nono}));

        auto regla2 = make_shared<ParaTodo>(x,
            make_shared<Disyuncion>(
                make_shared<Disyuncion>(
                    make_shared<Negacion>(misil_x),
                    make_shared<Negacion>(tiene_nono_x)),
                vende_west_x_nono)
        );
        motor.base_conocimiento.agregarFormula(regla2, motor.clausificador);

        // Clausula 3: ~Enemigo(x, America) | Hostil(x)
        auto enemigo_x_america = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Enemigo", vector<shared_ptr<Termino>>{x, america}));
        auto hostil_x = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Hostil", vector<shared_ptr<Termino>>{x}));

        auto regla3 = make_shared<ParaTodo>(x,
            make_shared<Disyuncion>(
                make_shared<Negacion>(enemigo_x_america),
                hostil_x)
        );
        motor.base_conocimiento.agregarFormula(regla3, motor.clausificador);

        // Clausula 4: ~Misil(x) | Arma(x)
        auto arma_x = make_shared<PredicadoFormula>(
            make_shared<Predicado>("Arma", vector<shared_ptr<Termino>>{x}));

        auto regla4 = make_shared<ParaTodo>(x,
            make_shared<Disyuncion>(
                make_shared<Negacion>(misil_x),
                arma_x)
        );
        motor.base_conocimiento.agregarFormula(regla4, motor.clausificador);

        cout << "\nEjemplo cargado!\n";
        cout << "Consulte: Criminal(West) para probar si West es criminal\n";
}

int main() {
    MotorInferencia motor;
    int opcion;

    cout << "===================================\n";
    cout << "  MOTOR DE INFERENCIA FOL\n";
    cout << "===================================\n";

    do {
        mostrarMenu();
        cin >> opcion;

        switch(opcion) {
            case 1:
                agregarHecho(motor);
                break;
            case 2:
                agregarRegla(motor);
                break;
            case 3:
                verBase(motor);
                break;
            case 4:
                if (motor.base_conocimiento.clausulas.empty()) {
                    cout << "\nBase vacia. Agregue datos primero.\n";
                } else {
                    hacerConsulta(motor);
                }
                break;
            case 5:
                cargarEjemplos(motor);
                break;
            case 6:
                cargarCasoWest(motor);
                break;
            case 7:
                motor.base_conocimiento.clausulas.clear();
                cout << "\nBase limpiada\n";
                break;
            case 0:
                cout << "\nAdios!\n";
                break;
            default:
                cout << "\nOpcion invalida\n";
        }

        if (opcion != 0) {
            cout << "\nPresione Enter...";
            cin.ignore();
            cin.get();
        }

    } while (opcion != 0);

    return 0;
}