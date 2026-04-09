/*
 * Universidad Mariano Gálvez
 * CURSO: Programación I
 * ESTUDIANTE: David Barrios
 * CARNET: 1690-25-22591
 * FECHA: 11 de Abril del 2026
 *
 * PROYECTO: Simulador de Mascota Virtual (POO)
 * DESCRIPCION: Implementacion de clases, objetos y metodos para 
 * simular el comportamiento de una mascota virtual (Cucco).
 */

#include <iostream>
#include <string>
#include <cstdlib> 
#include <thread>  
#include <chrono>  

using namespace std;

// Constantes para los colores de la interfaz en consola
const string RESET = "\033[0m";
const string ROJO = "\033[31m";
const string VERDE = "\033[32m"; 
const string AMARILLO = "\033[93m"; 
const string CIAN = "\033[36m";

// Definicion de la clase principal Mascota
class Mascota {
private:
    // Atributos privados en camelCase
    string nombre;
    int energia;
    int hambre;
    int felicidad;

public:
    // Constructor para inicializar la mascota con valores por defecto (Coincide con UML: NOMBREMASCOTA)
    Mascota(string nombreMascota) {
        nombre = nombreMascota;
        energia = 100;
        hambre = 0;
        felicidad = 100;
    }

    // Metodos publicos en snake_case para dibujar a Cucco
    void dibujar_cucco_normal() {
        cout << VERDE; 
        cout << "           / \\        " << endl;
        cout << "          /___\\       " << endl; 
        cout << "         (     )      " << endl;
        
        cout << AMARILLO; 
        cout << "        ( " << RESET << "o > o" << AMARILLO << " )     " << endl; 
        cout << "         \\_____/      " << endl; 
        cout << "          _||_        " << endl; 
        cout << RESET << endl;
    }

    void dibujar_cucco_triste() {
        cout << VERDE; 
        cout << "           / \\        " << endl;
        cout << "          /___\\       " << endl; 
        cout << "         (     )      " << endl;
        
        cout << AMARILLO;
        cout << "        ( " << RESET << "T _ T" << AMARILLO << " )     " << endl; 
        cout << "         \\_____/      " << endl; 
        cout << "          _||_        " << endl; 
        cout << RESET << endl;
    }

    // Metodos que modifican los estados de la mascota (Exactos a la infografia)
    void comer() {
        // Reduce hambre, aumenta energia
        hambre -= 30;
        if (hambre < 0) hambre = 0;
        
        energia += 15;
        if (energia > 100) energia = 100;
        
        cout << "\n" << VERDE << ">>> " << nombre << " esta comiendo... niam niam! (^0^)" << RESET << "\n";
    }

    void jugar() {
        // Aumenta felicidad, reduce energia
        felicidad += 20;
        if (felicidad > 100) felicidad = 100;
        
        energia -= 25;
        if (energia < 0) energia = 0;
        
        cout << "\n" << CIAN << ">>> " << nombre << " esta saltando y correteando! (^-^)" << RESET << "\n";
    }

    void dormir() {
        // Recupera toda la energia
        energia = 100;
        
        cout << "\n" << AMARILLO << ">>> Zzz... " << nombre << " esta roncando zzz... (-_-)" << RESET << "\n";
    }

    // Metodo extra para cuando pasa el tiempo en el menu
    void aburrirse() {
        felicidad -= 10;
        if (felicidad < 0) felicidad = 0;
        
        hambre += 5;
        if (hambre > 100) hambre = 100;
    }

    // Metodo para imprimir la interfaz de estadisticas (Con tus nombres originales)
    void mostrar_estado() {
        cout << CIAN << "  .---------------------------." << endl;
        cout << "  |     ESTADO DE " << nombre << "     |" << endl;
        cout << "  '---------------------------'" << RESET << endl;
        
        cout << "   Energia:   ["; pintar_barra(energia); cout << "] " << energia << "/100" << endl;
        cout << "   Hambre:    ["; pintar_barra(hambre, true); cout << "] " << hambre << "/100" << endl;
        cout << "   Felicidad: ["; pintar_barra(felicidad); cout << "] " << felicidad << "/100" << endl;
        
        cout << CIAN << "  '---------------------------'" << RESET << endl;
    }

    // Metodo auxiliar para generar una barra visual de progreso
    void pintar_barra(int valor, bool invertido = false) {
        int bloques = valor / 10;
        for (int i = 0; i < 10; ++i) {
            if (i < bloques) {
                if (invertido) {
                     if (bloques >= 7) cout << ROJO << "#" << RESET;
                     else cout << AMARILLO << "#" << RESET;
                } else {
                     if (bloques >= 7) cout << VERDE << "#" << RESET;
                     else if (bloques >= 4) cout << AMARILLO << "#" << RESET;
                     else cout << ROJO << "#" << RESET;
                }
            } else {
                cout << ".";
            }
        }
    }

    // Metodo para evaluar si los atributos estan en estado critico (Hambre alta o Energia baja)
    bool esta_triste() {
        return (hambre >= 70 || energia <= 30 || felicidad <= 30);
    }

    // Metodo para mostrar mensajes de advertencia
    void verificar_estado_animo() {
        if (hambre >= 70) {
            cout << ROJO << "\nALERTA! Tengo mucha hambre... Necesito una Semilla Deku! (T_T)" << RESET << "\n";
        }
        if (energia <= 30) {
            cout << ROJO << "\nALERTA! Me estoy durmiendo del cansancio... (T_T)" << RESET << "\n";
        }
        if (felicidad <= 30) {
            cout << ROJO << "\nALERTA! Estoy aburrido... Toca la Ocarina o Algo! (T_T)" << RESET << "\n";
        }
    }
};

// Clase controladora para gestionar la logica del programa
class JuegoMascota {
private:
    Mascota miMascota;

public:
    // Constructor que inicializa la mascota dentro del juego
    JuegoMascota(string nombreMascota) : miMascota(nombreMascota) {}

    // Metodo principal que contiene el ciclo del menu
    void iniciar_juego() {
        int opcion = 0;

        while (opcion != 5) {
            system("cls"); // Limpia la consola

            // Encabezado del juego
            cout << VERDE << "=========================================" << endl;
            cout << "       SIMULADOR DE MASCOTA VIRTUAL" << endl;
            cout << "           (Cucco con gorrito)"      << endl;
            cout << "=========================================" << RESET << endl;
            
            // Validacion visual de estado
            if (miMascota.esta_triste()) {
                miMascota.dibujar_cucco_triste();
            } else {
                miMascota.dibujar_cucco_normal();
            }
            
            miMascota.mostrar_estado();
            miMascota.verificar_estado_animo(); 
            
            // Opciones del usuario
            cout << AMARILLO << "\n>>> Que quieres hacer con Cucco?" << RESET << endl;
            cout << "   1. Jugar" << endl;
            cout << "   2. Comer" << endl;
            cout << "   3. Dormir" << endl;
            cout << "   4. Pasar tiempo (Ver Estado)" << endl;
            cout << "   5. Salir" << endl;
            cout << "\nElige una opcion (1-5): ";
            cin >> opcion;

            // Manejo de la opcion ingresada
            switch (opcion) {
                case 1:
                    miMascota.jugar();
                    esperar(2); 
                    break;
                case 2:
                    miMascota.comer();
                    esperar(2);
                    break;
                case 3:
                    miMascota.dormir();
                    esperar(2);
                    break;
                case 4:
                    cout << "\nEl tiempo pasa... Cucco se aburre esperando.";
                    miMascota.aburrirse();
                    esperar(2);
                    break;
                case 5:
                    cout << VERDE << "\nGuardando a Cucco en su corral... Regresa pronto!" << RESET << endl;
                    esperar(2);
                    break;
                default:
                    cout << ROJO << "\nOpcion no valida!" << RESET << endl;
                    esperar(2);
            }
        }
    }

    // Metodo auxiliar para detener la ejecucion brevemente
    void esperar(int segundos) {
        this_thread::sleep_for(chrono::seconds(segundos));
    }
};

int main() {
    // Instancia de la clase JuegoMascota e inicio de programa
    JuegoMascota miJuego("Cucco");
    miJuego.iniciar_juego();
    return 0;
}