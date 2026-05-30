#include <iostream>
#include <cstdlib>
#include <queue>
#include "arbin.h"
#include "abb.h"
#include "Excep_Ej6.h"
#include <stack>
#include <cmath>
#include <string>

// Recorridos

template <typename T>
void inorden(const Arbin<T>& a, const typename Arbin<T>::Iterador& r) {
    if (!r.arbolVacio()) {
        inorden(a, a.subIzq(r));
        cout << r.observar() << " ";
        inorden(a, a.subDer(r));
    }
}

template <typename T>
void preorden(const Arbin<T>& a, const typename Arbin<T>::Iterador& r) {
    if (!r.arbolVacio()) {
        cout << r.observar() << " ";
        preorden(a, a.subIzq(r));
        preorden(a, a.subDer(r));
    }
}

template <typename T>
void postorden(const Arbin<T>& a, const typename Arbin<T>::Iterador& r) {
    if (!r.arbolVacio()) {
        postorden(a, a.subIzq(r));
        postorden(a, a.subDer(r));
        cout << r.observar() << " ";
    }
}

template <typename T>
void anchura(const Arbin<T>& a) {
    if (!a.esVacio()) {
        queue<typename Arbin<T>::Iterador> c;
        typename Arbin<T>::Iterador ic = a.getRaiz();
        c.push(ic);
        while (!c.empty()) {
             ic = c.front();
             c.pop();
             cout << ic.observar() << " ";
             if (!a.subIzq(ic).arbolVacio())
                c.push(a.subIzq(ic));
             if (!a.subDer(ic).arbolVacio())
                c.push(a.subDer(ic));
        }
    }
}


/***************************************************************************/
/****************************** EJERCICIOS *********************************/
/***************************************************************************/
//Ejercicio 1

template <typename T>
int numHojasAux(const Arbin<T>& a, const typename Arbin<T>::Iterador& r) {
    if (r.arbolVacio()) {
        return 0;
    }

    if (a.subIzq(r).arbolVacio() && a.subDer(r).arbolVacio()) {
        return 1;
    }

    return numHojasAux(a, a.subIzq(r)) + numHojasAux(a, a.subDer(r));
}

template <typename T>
int numHojas(const Arbin<T>& a) {
    if (a.esVacio()) {
        return 0;
    }
    return numHojasAux(a, a.getRaiz());
}


/****************************************************************************/
//Ejercicio 2

template <typename T>
Arbin<T> simetricoAux(const Arbin<T>& a, const typename Arbin<T>::Iterador& r) {
    if (r.arbolVacio()) {
        return Arbin<T>();
    }

    return Arbin<T>(
        r.observar(),
        simetricoAux(a, a.subDer(r)),
        simetricoAux(a, a.subIzq(r))
    );
}

template <typename T>
Arbin<T> simetrico(const Arbin<T>& a) {
    if (a.esVacio()) {
        return Arbin<T>();
    }
    return simetricoAux(a, a.getRaiz());
}

/****************************************************************************/
//Ejercicio 3

template <typename T>
void recorridoZigzag(const Arbin<T>& a, char sentido) {
    if (a.esVacio()) return;

    stack<typename Arbin<T>::Iterador> pilaActual;
    stack<typename Arbin<T>::Iterador> pilaSiguiente;

    pilaActual.push(a.getRaiz());

    bool izqADer = (sentido == 'I');

    while (!pilaActual.empty()) {
        typename Arbin<T>::Iterador it = pilaActual.top();
        pilaActual.pop();

        if (!it.arbolVacio()) {
            cout << it.observar() << " ";

            if (izqADer) {
                if (!a.subIzq(it).arbolVacio()) pilaSiguiente.push(a.subIzq(it));
                if (!a.subDer(it).arbolVacio()) pilaSiguiente.push(a.subDer(it));
            } else {
                if (!a.subDer(it).arbolVacio()) pilaSiguiente.push(a.subDer(it));
                if (!a.subIzq(it).arbolVacio()) pilaSiguiente.push(a.subIzq(it));
            }
        }

        if (pilaActual.empty()) {
            izqADer = !izqADer;
            swap(pilaActual, pilaSiguiente);
        }
    }
}

/******************************************************************************/
//Ejercicio 4

template <typename T>
int contarNodos(const Arbin<T>& a, const typename Arbin<T>::Iterador& r)
{
    if (r.arbolVacio())
    {
        return 0;
    }
    return 1 + contarNodos(a, a.subIzq(r)) + contarNodos(a, a.subDer(r));
}

template <typename T>
bool compensadoAux(const Arbin<T>& a, const typename Arbin<T>::Iterador& r)
{
    if (r.arbolVacio() || (a.subIzq(r).arbolVacio() && a.subDer(r).arbolVacio()))
    {
        return true;
    }

    int nodosIzq = contarNodos(a, a.subIzq(r));
    int nodosDer = contarNodos(a, a.subDer(r));

    if (std::abs(nodosIzq - nodosDer) > 1)
    {
        return false;
    }

    return compensadoAux(a, a.subIzq(r)) && compensadoAux(a, a.subDer(r));
}

template <typename T>
bool compensado(const Arbin<T>& a)
{
    if (a.esVacio())
    {
        return true;
    }
    return compensadoAux(a, a.getRaiz());
}

/*****************************************************************************/
//Ejercicio 5

template <typename T>
void palabrasAux(const Arbin<T>& a, const typename Arbin<T>::Iterador& r, string prefijo)
{
    if (r.arbolVacio())
    {
        return;
    }

    prefijo += r.observar();

    if (a.subIzq(r).arbolVacio() && a.subDer(r).arbolVacio())
    {
        cout << prefijo << endl;
    }
    else
    {
        palabrasAux(a, a.subIzq(r), prefijo);
        palabrasAux(a, a.subDer(r), prefijo);
    }
}

template <typename T>
void palabras(const Arbin<T>& a)
{
    if (!a.esVacio())
    {
        palabrasAux(a, a.getRaiz(), "");
    }
}

/******************************************************************************/
//Ejercicio 6

void siguienteMayorAux(const ABB<int>& a, const typename ABB<int>::Iterador& r, int x, int& sm) {
    if (r.arbolVacio()) return;

    int eRaiz = r.observar();

    if (eRaiz > x) {
        sm = eRaiz;
        siguienteMayorAux(a, a.subIzq(r), x, sm);
    }
    else {
        siguienteMayorAux(a, a.subDer(r), x, sm);
    }
}

int siguienteMayor(const ABB<int>& a, int x) throw (NoHaySiguienteMayor) {
    int sm = 0;
    if (!a.esVacio()) {
        siguienteMayorAux(a, a.getRaiz(), x, sm);
    }

    if (sm == 0) {
        throw NoHaySiguienteMayor();
    }
    return sm;
}

/******************************************************************************/
//Ejercicio 7

template <typename T>
int posicionInordenAux(const ABB<T>& a, const typename ABB<T>::Iterador& r, T x, int acumulado) {
    if (r.arbolVacio()) {
        return 0;
    }

    T valorActual = r.observar();

    int nodosIzquierda = contarNodos(a, a.subIzq(r));

    if (x == valorActual) {
        return acumulado + nodosIzquierda + 1;
    }
    else if (x < valorActual) {
        return posicionInordenAux(a, a.subIzq(r), x, acumulado);
    }
    else {
        return posicionInordenAux(a, a.subDer(r), x, acumulado + nodosIzquierda + 1);
    }
}

template <typename T>
int posicionInorden(const ABB<T>& a, T x) {
    if (a.esVacio()) return 0;
    return posicionInordenAux(a, a.getRaiz(), x, 0);
}

/******************************************************************************/
//Ejercicio 8

/*
template <typename T>
bool haySumaCaminoAux(const Arbin<int>& a, const typename Arbin<int>::Iterador& r, int suma, int acumulado){
    if(r.arbolVacio()) return false;

    int valorActual = r.observar();

    if((acumulado + valorActual) > suma){
        return false;
    }
    if(!haySumaCaminoAux(a,a.subDer(r), suma, acumulado + valorActual)){
        return haySumaCaminoAux(a,a.subIzq(r), suma, acumulado + valorActual);
    }
    else return true;
}

template <typename T>
bool haySumaCamino(const Arbin<int>& a, int suma){
    if(a.esVacio()){
        if(suma == 0) return true;
        else return false;
    }
    return haySumaCaminoAux(a, a.getRaiz(), suma, 0);
}

*/
/****************************************************************************/
/****************************************************************************/
int main(int argc, char *argv[])
{
    Arbin<char> A('t', Arbin<char>('m', Arbin<char>(),
                                        Arbin<char>('f', Arbin<char>(), Arbin<char>())),
                       Arbin<char>('k', Arbin<char>('d', Arbin<char>(), Arbin<char>()),
                                        Arbin<char>()));

    Arbin<char> B('t', Arbin<char>('n', Arbin<char>(), //n e d t f m n
                                        Arbin<char>('d', Arbin<char>('e', Arbin<char>(), Arbin<char>()),
                                                         Arbin<char>())),
                       Arbin<char>('m', Arbin<char>('f', Arbin<char>(), Arbin<char>()),
                                        Arbin<char>('n', Arbin<char>(), Arbin<char>())));

    Arbin<char> D('t', Arbin<char>('k', Arbin<char>('d', Arbin<char>(), Arbin<char>()),
                                        Arbin<char>()),
                       Arbin<char>('m', Arbin<char>(),
                                        Arbin<char>('f', Arbin<char>(), Arbin<char>())));

    Arbin<char> E('o', Arbin<char>('r', Arbin<char>(),
                                        Arbin<char>('o', Arbin<char>(), Arbin<char>())),
                       Arbin<char>('l', Arbin<char>('a', Arbin<char>(), Arbin<char>()),
                                        Arbin<char>('e', Arbin<char>(), Arbin<char>())));

    Arbin<int> F(2, Arbin<int>(7, Arbin<int>(2, Arbin<int>(), Arbin<int>()),
                                  Arbin<int>(6, Arbin<int>(5, Arbin<int>(), Arbin<int>()),
                                                Arbin<int>(11, Arbin<int>(), Arbin<int>()))),
                    Arbin<int>(5, Arbin<int>(),
                                  Arbin<int>(9, Arbin<int>(),
                                                  Arbin<int>(4, Arbin<int>(), Arbin<int>()))));

    ABB<int> BB6, BB7;



    // NUMERO HOJAS //
    cout << "Num. hojas del arbol B: " << numHojas(B) << endl;
    cout << "Num. hojas del arbol E: " << numHojas(E) << endl << endl;

    // COPIA SIMETRICA //
    Arbin<char> C = simetrico(B);
    cout << "Recorrido en inorden del arbol B: " << endl;
    inorden(B, B.getRaiz());
    cout << endl << "Recorrido en inorden del arbol C: " << endl;
    inorden(C, C.getRaiz());
    cout << endl << endl;


    // RECORRIDO EN ZIG-ZAG //
    cout << "Recorrido en zigzag I de B:\n";
    recorridoZigzag(B, 'I');
    cout << endl;
    cout << "Recorrido en zigzag D de C:\n";
    recorridoZigzag(C, 'D');
    cout << endl << endl;

    // COMPENSADO //
    cout << "Esta A compensado?:";
    cout << (compensado(A) ? " SI" : " NO") << endl;
    cout << "Esta B compensado?:";
    cout << (compensado(B) ? " SI" : " NO") << endl << endl;

    // PALABRAS DE UN ARBOL //
    cout << "PALABRAS DE A:\n";
    palabras(E);
    cout << "PALABRAS DE B:\n";
    palabras(B);
    cout << endl;

    // SIGUIENTE MAYOR
    BB6.insertar(8); BB6.insertar(3); BB6.insertar(10); BB6.insertar(1); BB6.insertar(6);
    BB6.insertar(14); BB6.insertar(4); BB6.insertar(7); BB6.insertar(13);
    try
    {
        cout << "Siguiente mayor en BB6 de 5: " << siguienteMayor(BB6, 5) << endl;
        cout << "Siguiente mayor en BB6 de 8: " << siguienteMayor(BB6, 8) << endl;
        cout << "Siguiente mayor en BB6 de 13: " << siguienteMayor(BB6, 13) << endl;
        cout << "Siguiente mayor en BB6 de 14: " << siguienteMayor(BB6, 14) << endl;
    }
    catch(const NoHaySiguienteMayor& e)
    {
        cout << e.Mensaje() << endl << endl;
    }

    // POSICION INORDEN //
    BB7.insertar(5); BB7.insertar(1); BB7.insertar(3); BB7.insertar(8); BB7.insertar(6);
    cout << "Posicion Inorden en BB7 de 3: ";
    cout << posicionInorden(BB7, 3);
    cout << endl << "Posicion Inorden en BB7 de 8: ";
    cout << posicionInorden(BB7, 8);
    cout << endl << "Posicion Inorden en BB7 de 7: ";
    cout << posicionInorden(BB7, 7);
    cout << endl << endl;
/*
    // SUMA CAMINO
    cout << "Hay un camino de suma 26 en F?:";
    cout << (haySumaCamino(F, 26) ? " SI" : " NO") << endl;
    cout << "Hay un camino de suma 9 en F?:";
    cout << (haySumaCamino(F, 9) ? " SI" : " NO") << endl;

    */
    system("PAUSE");
    return 0;
}
