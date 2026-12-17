#include <iostream>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <vector>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <cassert>

using namespace std;

//////////////////////////////////////////////////////////////////
//           PROTOTIPOS DE FUNCIONES DEL PROYECTO               //
//////////////////////////////////////////////////////////////////


//========= INTERFAZ E INTERACCIÓN CON EL USUARIO ================
void conespacios(string c);
void imprimirEncabezado(const string& titulo);
void menu();
void nuevaoperacion();
void EncabezadoEleccion(char eleccion);
bool opcionvalida(char l);

////////================ ARITMÉTICA DE FRACCIONES ======================
long long binaryGCD(long long a, long long b);
long long lcm(long long a, long long b);
void simplificar(long long* frac);
long long* crearFraccion(long long num, long long den);
long long* multiplicarFracciones(long long* f1, long long* f2);
long long* dividirFracciones(long long* f1, long long* f2);
long long* sumarFracciones(long long* f1, long long* f2);

//=========== FUNCIONES AUXILIARES PARA POLINOMIOS ===============
long long grado(long long** P);
long long** ajustarGrado(long long** P);
void liberarPolinomio(long long** p);
void liberarVectorPolinomios(long long*** vec);
void liberarMatrizPolinomios(long long*** mat);
long long** creaPolinomio(long long gradoMax);
long long** copiaPolinomio(long long** P);
long long** desplazaPolinomio(long long** P, long long k);
long long* coefLider(long long** P);
bool esCero(long long** P);
long long** multiplicarEscalarFraccion(long long* esc, long long** pol);
long long** dividirEscalarFraccion(long long* esc, long long** pol);
long long** agregarCerosPol(long long** pol, int n);
long long** Desplazar(long long** P, int n);
long long*** dividirArregloPolinomio(long long** original, int m);

//================= FUNCIONES PRINCIPALES ========================
long long** sumaPolyArr(long long** p1, long long** p2);
long long** karatsuba(long long** u, long long** v);
long long** multiplicarPoly(long long** p1, long long** p2);
long long*** dividirPolinomiosRacionales(long long** U, long long** V);
long long* evaluar(long long** pol, char x[]);
long long** derivarPolinomio(long long** pol);
long long** integrarPolinomio(long long** pol);

//=========== MATRICES DE POLINOMIOS & HALF-GCD ==================
long long*** identidadMatriz();
long long*** splitPolynomialArr(long long** P, long long t);
long long*** productoMatrizVector(long long*** A, long long*** V);
long long*** matrizTq(long long** q);
long long*** productoMatrices2x2(long long*** A, long long*** B);
long long*** halfGCD(long long** U, long long** V);
long long*** MGCD(long long** U, long long** V);

//======== PROCESAMIENTO E IMPRESIÓN DE POLINOMIOS ===============
long long** polToArr(char pol[]);
void parseFraccion(const char* str, long long& numerador, long long& denominador);
void imprimirCoef(long long** coef);
void eliminarEspacios(char* str);

//=======================================================================================================

//////////////INTERFAZ E INTERACCION CON EL USUARIO//////////////
void conespacios(string c){
    int n = c.size();
    for(int i=0; i<n; i++){
        cout<<c[i]<<" ";
    }
}
void imprimirEncabezado(const string& titulo) {
    const int ancho = 77;
    int h = ancho-2;
    int espacios = (ancho - 2*titulo.size()-1) / 2;
    if (espacios < 0) espacios = 0;
    cout << "\n" << string(ancho, '=') << "\n";
    cout <<"|"<< string(espacios+1, ' ');
    conespacios(titulo);
    cout<<string(espacios-2, ' ')<<"|";
    cout<<endl;
    cout << string(ancho, '=') << "\n\n";
}
void menu(){ //Esta funcion solo imprime el menu
        cout << "-----------------------------------------------------------------------------\n";
        cout << "|  Que operacion deseas realizar?                                           |\n";
        cout << "|                                                                           |\n";
        cout << "|  [s]     Suma                                                             |\n";
        cout << "|  [r]     Resta                                                            |\n";
        cout << "|  [m]     Multiplicacion                                                   |\n";
        cout << "|  [/]     Division                                                         |\n";
        cout << "|  [g]     Maximo Comun Divisor                                             |\n";
        cout << "|  [e]     Evaluar polinomio                                                |\n";
        cout << "|  [d]     Derivar polinomio                                                |\n";
        cout << "|  [i]     Integrar polinomio                                               |\n";
        cout << "-----------------------------------------------------------------------------\n";
        cout <<"> ";
}
void nuevaoperacion(){
        cout << "-----------------------------------------------------------------------------\n";
        cout << "|  Desea realizar una nueva operacion?                                      |\n";
        cout << "|                                                                           |\n";
        cout << "|  [s] Si                                                                   |\n";
        cout << "|  [n] no                                                                   |\n";
        cout << "-----------------------------------------------------------------------------\n";
        cout <<"> ";
}
void EncabezadoEleccion(char eleccion){
    switch (eleccion)
    {
    case 's': imprimirEncabezado("SUMA DE POLINOMIOS");
        break;
    case 'r': imprimirEncabezado("RESTA DE POLINOMIOS");
        break;
    case 'm': imprimirEncabezado("MULTIPLICACION DE POLINOMIOS");
        break;
    case '/': imprimirEncabezado("DIVISION DE POLINOMIOS");
        break;
    case 'g': imprimirEncabezado("MCD DE POLINOMIOS");
        break;
    default: break;
    }
}
bool opcionvalida(char l){
    if (l=='s' or l=='r' or l=='m' or l=='d' or l=='g' or l=='e' or l=='/' or l=='i'){
        return true;
    }else{return false;}
}

///////////////////ARITMÉTICA DE FRACCIONES/////////////////////

long long binaryGCD(long long a, long long b) {
    if (a == 0) return b;
    if (b == 0) return a;
    if (a<0) a=-1*a;
    if(b<0) b=-1*b;
    int shift;
    for (shift = 0; ((a | b) & 1) == 0; ++shift) {
        a >>= 1;
        b >>= 1;
    }
    while ((a & 1) == 0) a >>= 1;
    do {
        while ((b & 1) == 0) b >>= 1;
        if (a > b) {
            long long temp = a;
            a = b;
            b = temp;
        }
        b = b - a;
    } while (b != 0);
    return a << shift;
}
long long lcm(long long a, long long b) {
    return (a / binaryGCD(a, b)) * b;
}

void simplificar(long long* frac) {
    long long g = binaryGCD(frac[0], frac[1]);
    if (g != 0) {
        frac[0] /= g;
        frac[1] /= g;
    }
    if (frac[1] < 0) {
        frac[0] = -frac[0];
        frac[1] = -frac[1];
    }
}
long long* crearFraccion(long long num, long long den) {
    long long* frac = new long long[2];
    frac[0] = num;
    frac[1] = den;
    return frac;
}

long long* multiplicarFracciones(long long* f1, long long* f2) {
    long long* res = new long long[2];
    res[0] = f1[0] * f2[0];
    res[1] = f1[1] * f2[1];
    simplificar(res);
    return res;
}
long long* dividirFracciones(long long* f1, long long* f2) {
    if (f2[0] == 0) {
        cerr << "Error: división por cero en fracción." << endl;
        exit(EXIT_FAILURE);
    }
    long long* res = new long long[2];
    res[0] = f1[0] * f2[1];
    res[1] = f1[1] * f2[0];
    simplificar(res);
    return res;
}
long long* sumarFracciones(long long* f1, long long* f2) {
    long long* res = new long long[2];
    res[0] = f1[0] * f2[1] + f1[1] * f2[0];
    res[1] = f1[1] * f2[1];
    simplificar(res);
    return res;
}

//////////////////// FUNCIONES AUXILIARES PARA MANEJO DE POLINOMIOS /////////////////

long long grado(long long** P) { //Obtiene el grado real del polinomio
    long long size = P[0][0];
    for (int i = size; i >= 1; --i) {
        if (P[i][0] != 0)
            return i - 1;
    }
    return 0;
}
long long** ajustarGrado(long long** P) {
/*Crea un polinomio que evita guardar grados mayores que tienen coeficiente 0*/
    long long nuevoGrado = grado(P);
    long long** R = creaPolinomio(nuevoGrado);
    for (int i = 1; i <= nuevoGrado + 1; ++i) {
        R[i][0] = P[i][0];
        R[i][1] = P[i][1];
    }
    return R;
}
void liberarPolinomio(long long** p) { //libera la memoria reservada para almacenar un polinomio
    long long grado = p[0][0];
    for (int i = 0; i <= grado; i++) {
        delete[] p[i];
    }
    delete[] p;
}
void liberarVectorPolinomios(long long*** vec) {
    liberarPolinomio(vec[0]);
    liberarPolinomio(vec[1]);
    delete[] vec;
}
void liberarMatrizPolinomios(long long*** mat) {
    for (int i = 0; i < 4; ++i) {
        liberarPolinomio(mat[i]);
    }
    delete[] mat;
}

long long** creaPolinomio(long long gradoMax) {
    /*Reserva memoria para guardar un polinomio de grado = gradoMax inicializado con 0
      en todas las posiciones y en la posicion [0][0] se almacena el grado + 1
    */
    long long size = gradoMax + 2;
    long long** Q = new long long*[size];
    for (int i = 0; i < size; ++i) {
        Q[i] = new long long[2]{0, 1};
    }
    Q[0][0] = size-1;
    Q[0][1] = 1;
    return Q;
}
long long** copiaPolinomio(long long** P) {//Crea una copia exacta del polinomio P
    long long count = P[0][0];
    long long** C = new long long*[count+1];
    for (int i = 0; i <= count; ++i) {
        C[i] = new long long[2];
        C[i][0] = P[i][0];
        C[i][1] = P[i][1];
    }
    return C;
}
long long** desplazaPolinomio(long long** P, long long k) {
 /*Crea un polinomio de gradoRes = gradoP + K, rellenando los primeros K valores
 con 0  */
    long long gradoP   = grado(P);
    long long sizeP   = P[0][0] + 1;
    long long gradoRes = gradoP + k;

    long long** R = creaPolinomio(gradoRes);
    for (long long i = 1; i < sizeP; ++i) {
        long long j = i + k;
        R[j][0] = P[i][0];
        R[j][1] = P[i][1];
    }
    return R;
}

long long* coefLider(long long** P) {//obtiene el coeficiente del grado mas grande del polinomio
    long long d = grado(P);
    return P[d+1];
}

bool esCero(long long** P) {//Verifica si P es el polinomio 0

    long long gradoP = P[0][0];
    for (int i = 1; i <= gradoP; ++i) {
        if (P[i][0] != 0) {//recorre buscando algun coeficiente distinto de 0
            return false;
        }
    }
    return true;
}

long long** multiplicarEscalarFraccion(long long* esc, long long** pol) {//Multiplica un polinomio por un escalar racional
    long long grad= grado(pol);

    long long** res= creaPolinomio(grad);

    for (int i = 1; i <= grad +1; ++i) {
        delete[]res[i];
        res[i] = multiplicarFracciones(pol[i], esc);
    }

    return res;
}
long long** dividirEscalarFraccion(long long* esc, long long** pol) {
    long long inv[2] = { esc[1], esc[0] };
    return multiplicarEscalarFraccion(inv, pol);
}
long long** agregarCerosPol(long long** pol, int n) { // pol = polinomio y n = grado del nuevo polinomio
    int gradoMasUno = pol[0][0];

    // Creaamos el arreglo
   long long** nuevo=  creaPolinomio(n-1);

    // Copiar los terminos originales
    for (int i = 1; i <= gradoMasUno; i++) {
        nuevo[i][0] = pol[i][0];
        nuevo[i][1] = pol[i][1];
    }

    return nuevo;
}
long long** Desplazar(long long** P, int n) {
    int grado_mas1 = P[0][0];
    // x^g * x^n = x^(g+n)
    int w = grado_mas1 + n;

    // Creamos el Arreflo
    long long** R = creaPolinomio(w-1);

    // Copio coeficientes originales desplazados
    for (int j = 1; j <= grado_mas1; ++j) {
        R[j + n][0] = P[j][0];
        R[j + n][1] = P[j][1];
    }

    return R;
}
long long*** dividirArregloPolinomio(long long** original, int m) {
    // Creamos un Arreglo que contiene 2 polinomios
    long long*** resultado = new long long**[2];

    // PARTE BAJA: términos de grado 0..m-1
    long long** bajo = creaPolinomio(m-1);

    // Copiamos los coeficientes de [1..m]
    for (int i = 1; i <= m; i++) {
        bajo[i][0] = original[i][0];
        bajo[i][1] = original[i][1];
    }

    // PARTE ALTA: términos de grado m..2*m-1

    long long** alto = creaPolinomio(m-1);

    // Copiamos los coeficientes de[m+1..2*m]
    for (int i = 1; i <= m; i++) {
        alto[i][0] = original[m + i][0];
        alto[i][1] = original[m + i][1];
    }

    resultado[0] = bajo;
    resultado[1] = alto;
    return resultado;
}

/////////////FUNCIONES PRINCIPALES///////////////////

long long** sumaPolyArr(long long** p1, long long** p2) {
    /*INPUT : dos polinomios con coeficientes racionales P1(x) y P2(x)
      OUTPUT: un polinomio w = P1(x) + P2(x)
      */
    long long n = grado(p1)+1;
    long long m = grado(p2)+1;
    long long max = (n > m) ? n : m;

    long long** w = creaPolinomio(max-1);

    long long* a = new long long[2];
    long long* b = new long long[2];

    for (int i = 1; i <= max; i++) {
        if (i > n) {
            a[0] = 0; a[1] = 1;
        } else {
            a[0] = p1[i][0];
            a[1] = p1[i][1];
        }

        if (i > m) {
            b[0] = 0; b[1] = 1;
        } else {
            b[0] = p2[i][0];
            b[1] = p2[i][1];
        }
        delete[]w[i];
        w[i] = sumarFracciones(a, b);
    }

    delete[] a;
    delete[] b;

    long long** wajustado = ajustarGrado(w);
    liberarPolinomio(w);
    return wajustado;
}
long long** karatsuba(long long** u, long long** v){
/*INPUT : dos polinomios con coeficientes racionales U(x) y V(x)
  OUTPUT: un polinomio producto w = P1(x)P2(x)
*/

    // Caso Base; ambos polinomios son de grado 0
    if (u[0][0] == 1 && v[0][0] == 1) {
    long long* product_frac = multiplicarFracciones(u[1], v[1]);

    // Creamos un nuevo arreglo
    long long** productt = creaPolinomio(0);
    productt[1][0] = product_frac[0];
    productt[1][1] = product_frac[1];

    delete[] product_frac;
    return productt;
    }

    int n = max(u[0][0], v[0][0]);
    if (n % 2 != 0) n++;

    // Agregamos 0´s a la izquierda
    long long** u_ext = agregarCerosPol(u, n);
    long long** v_ext = agregarCerosPol(v, n);

    // Partimos el primer Arreglo en mitades
    int m = n / 2;
    // u(x) = u_high * x^n/2 + u_low
    long long*** partes_u = dividirArregloPolinomio(u_ext, m);
    long long** u_low = partes_u[0];
    long long** u_high = partes_u[1];

    // Partimos el segundo Arreglo en mitades
    // v(x) = v_high * x^n/2 + v_low
    long long*** partes_v = dividirArregloPolinomio(v_ext, m);
    long long** v_low = partes_v[0];
    long long** v_high = partes_v[1];

    long long** m2 = karatsuba(u_high, v_high); 		// producto de las mitades altas (m2)
    long long** m3 = karatsuba(u_low, v_low); 		    // producto de las mitades bajas (m3)

    long long** sum1 = sumaPolyArr(u_low, u_high);
    long long** sum2 = sumaPolyArr(v_low, v_high);
    long long** m1 = karatsuba(sum1, sum2);             // m1 = (u_high + u_low)(v_high + v_low)

    long long** temp = sumaPolyArr(m2, m3);             // temp = m2 + m3
    long long neg[2] = {-1,1};
    long long** negtemp= multiplicarEscalarFraccion(neg,temp);
    long long** m_def = sumaPolyArr(m1, negtemp); 			// m_def = m1 - temp
    long long** m2_desp = Desplazar(m2, 2 * m); 	        // Desplaza m2 a la izquierda 2m = n (m2 * x^n)
    long long** m_def_desp = Desplazar(m_def, m); 		// Desplaza m_def a la izquierda m = n/2 (m_def * x^(n/2))


    // Sumamos los resultados (u(x) * v(x) = m2 * x^n + m_def * x^(n/2) + m3)
    long long** res = sumaPolyArr(m2_desp, m_def_desp);
    long long** resultado = sumaPolyArr(res, m3);

    liberarPolinomio(temp);
    liberarPolinomio(u_ext);
    liberarPolinomio(v_ext);
    liberarVectorPolinomios(partes_u);
    liberarVectorPolinomios(partes_v);
    liberarPolinomio(sum1);
    liberarPolinomio(sum2);
    liberarPolinomio(m3);
    liberarPolinomio(m2);
    liberarPolinomio(m1);
    liberarPolinomio(negtemp);
    liberarPolinomio(m_def);
    liberarPolinomio(m2_desp);
    liberarPolinomio(m_def_desp);
    liberarPolinomio(res);

    return resultado;
}

long long** multiplicarPoly(long long** p1, long long** p2) {
/*INPUT : dos polinomios con coeficientes racionales P1(x) y P2(x)
  OUTPUT: un polinomio producto w = P1(x)P2(x)
*/
    long long n = grado(p1)+1;
    long long m = grado(p2)+1;
    long long len = n + m;

    long long** w = creaPolinomio(len-1);

    long long* temp1;
    for (int i = n; i > 0; i--) {
        for (int j = m; j > 0; j--) {
            temp1 = multiplicarFracciones(p1[i], p2[j]);
            long long* suma = sumarFracciones(temp1, w[i + j - 1]);
            delete[] temp1;
            delete[] w[i + j - 1];
            w[i + j - 1] = suma;
        }
    }
    long long** wajustado = ajustarGrado(w);
    liberarPolinomio(w);
    return wajustado;
}

long long*** dividirPolinomiosRacionales(long long** U, long long** V) {
/*INPUT : dos polinomios con coeficientes raconales U(x) V(x)
  OUTPUT: un arreglo de polinomios que contiene cociente y residuo [Q(x),R(x)]
*/

    long long degU = grado(U);
    long long degV = grado(V);
    if (degV < 0) {
        cerr << " División por polinomio cero.\n";
        exit(EXIT_FAILURE);
    }

    long long** Q = creaPolinomio(max(degU - degV, 0LL));
    long long** R = copiaPolinomio(U);
    long long* leadV = coefLider(V);
    while (grado(R) >= degV && !esCero(R)) {

        long long degR = grado(R);
        long long delta = degR - degV;

        long long* leadR = coefLider(R);
        long long* qk = dividirFracciones(leadR, leadV);
        long long** qkV = multiplicarEscalarFraccion(qk, V);
        long long** qkVx = desplazaPolinomio(qkV, delta);

        // Actualizar Q
        long long** termQ = creaPolinomio(delta);
        termQ[delta + 1][0] = qk[0];
        termQ[delta + 1][1] = qk[1];
        long long** newQ = sumaPolyArr(Q, termQ);

        liberarPolinomio(Q);
        Q = newQ;
        // Actualizar R
        long long fracNeg[2] = {-1,1};
        long long** qkVxNeg = multiplicarEscalarFraccion(fracNeg, qkVx);

        long long** newR = sumaPolyArr(R, qkVxNeg);

        liberarPolinomio(R);
        R = newR;

        delete[] qk;
        liberarPolinomio(qkV);
        liberarPolinomio(qkVx);
        liberarPolinomio(termQ);
        liberarPolinomio(qkVxNeg);
    }

    long long** Qajustado = ajustarGrado(Q);
    long long** Rajustado = ajustarGrado(R);
    liberarPolinomio(Q);
    liberarPolinomio(R);
    long long*** resultado = new long long**[2];
    resultado[0] = Qajustado;
    resultado[1] = Rajustado;
    return resultado;
}
long long* evaluar(long long** pol, char x[]) {
    /*INPUT : Un polinomio P(x) y una valor de x=a
      OUTPUT: P(a) el resulatdo de evalar P en x=a
    */
    long long* res, *prodtemp, *X, *newres;
    long long numerador, denominador;
    int k = grado(pol)+1;

    // dividir x como fracción en numerador y denominador
    char* slash = strchr(x, '/');
    if (slash) {
        char temp[40];
        size_t len = slash - x;
        strncpy(temp, x, len);
        temp[len] = '\0';
        numerador = strtoll(temp, nullptr, 10);
        denominador = strtoll(slash + 1, nullptr, 10);
    } else {
        numerador = strtoll(x, nullptr, 10);
        denominador = 1;
    }
    //verificar división por 0
    if (denominador == 0) {
        cerr << "Error: división por cero en la entrada \"" << x << "\"" << endl;
        exit(EXIT_FAILURE);
    }
    X = new long long[2]{numerador, denominador}; // Crear fracción X
    res = new long long[2];                // Copiar último termino del polinomio
    res[0] = pol[k][0];
    res[1] = pol[k][1];
    for(int i = k - 1; i > 0; i--) {          // Método de Horner
        prodtemp = multiplicarFracciones(res, X);
        delete[] res;
        newres = sumarFracciones(prodtemp, pol[i]); // + a_i
        delete[] prodtemp;
        res = newres;
    }
    delete[] X;
    return res;
}
long long** derivarPolinomio(long long** pol) {
    long long d = grado(pol);
    if (d == 0) {
        return creaPolinomio(0);
    }
    long long** derivado = creaPolinomio(d - 1);
    for (long long i = 1; i <= d; ++i) {
        long long* coef_original = pol[i + 1];
        long long* factor_i = crearFraccion(i, 1);
        long long* nuevo_coef = multiplicarFracciones(coef_original, factor_i);
        delete[] factor_i;
        delete[] derivado[i];
        derivado[i] = nuevo_coef;
    }

    return derivado;
}

long long** integrarPolinomio(long long** pol) {
    long long d = grado(pol);
    long long** integrado = creaPolinomio(d + 1);

    for (long long i = 0; i <= d; ++i) {
        long long* coef_original = pol[i + 1];
        if (coef_original[0] == 0) {
            continue;
        }
        long long* divisor = crearFraccion(i + 1, 1);
        long long* nuevo_coef = dividirFracciones(coef_original, divisor);
        delete[] divisor;
        delete[] integrado[i + 2];
        integrado[i + 2] = nuevo_coef;
    }
    return integrado;
}

//////////////////// MATRICES DE POLINOMIOS Y HALF GCD ///////////////

long long*** identidadMatriz() {        // crea la matriz [1   0]
  long long*** I = new long long**[4];  //                [0   1]
  // (0,0) = 1
  I[0] = creaPolinomio(0);
  I[0][1][0] = 1;
  // (0,1) = 0
  I[1] = creaPolinomio(0);
  I[1][1][0] = 0;
  // (1,0) = 0
  I[2] = creaPolinomio(0);
  I[2][1][0] = 0;
  // (1,1) = 1
  I[3] = creaPolinomio(0);
  I[3][1][0] = 1;
  return I;
}

long long*** splitPolynomialArr(long long** P, long long t) {
/*INPUT : un polinomio P(x) y una posición donde se divide el polinomio
  OUTPUT: Devuelve arreglo [A0, A1] donde P(x) en A0(x) + x^t A1(x)
*/
    long long degP = grado(P);
    if (t < 0) t = 0;
    long long deg0 = (t > 0 ? min(t-1, degP) : 0LL);
    long long deg1 = (degP >= t ? degP - t : 0LL);
    // Crear A0 y A1 con sus grados
    long long** A0 = creaPolinomio(deg0);
    long long** A1 = creaPolinomio(deg1);
    // Copiar coeficientes bajos a A0: para i = 0..degP
    for (int i = 0; i <= deg0; i++) {
        A0[i+1][0]=P[i+1][0];
        A0[i+1][1]=P[i+1][1];

    }
    // Copiar coeficientes altos a A1: x^i con i>=t mapeado a x^(i-t)
    for (int i = t; i <= degP; i++) {
        long long j = i - t;         // grado en A1
        A1[j+1][0] = P[i+1][0];
        A1[j+1][1] = P[i+1][1];
    }
    // Los huecos restantes en A1 ya son ceros tras creaPolinomio
    // Empaquetar resultados en un único long long*** de tamaño 2
    long long*** R = new long long**[2];
    R[0] = A0;
    R[1] = A1;
    return R;
}

long long*** productoMatrizVector(long long*** A, long long*** V) {    //   [A[0]  A[1]] * [v[0]]  = [R[0]]
    long long*** R = new long long**[2];                               //   [A[2]  A[3]]   [V[1]]    [R[1]]
    // R[0] = A0 * V[0] + A1 * V[1]
    long long** r0a = karatsuba(A[0], V[0]);
    long long** r0b = karatsuba(A[1], V[1]);
    R[0] = sumaPolyArr(r0a, r0b);
    liberarPolinomio(r0a);
    liberarPolinomio(r0b);
    // R[1] = A2 * V[0] + A3 * V[1]
    long long** r1a = karatsuba(A[2], V[0]);
    long long** r1b = karatsuba(A[3], V[1]);
    R[1] = sumaPolyArr(r1a, r1b);
    liberarPolinomio(r1a);
    liberarPolinomio(r1b);
    return R;
}

long long*** matrizTq(long long** q) {         //crea la matriz de polinomios [0   1]
    long long*** T = new long long**[4];       //                             [1  -q]
    T[0] = creaPolinomio(0); // 0
    T[1] = creaPolinomio(0); // 1
    T[1][1][0] = 1;
    T[2] = creaPolinomio(0); // 1
    T[2][1][0] = 1;
    long long* neg= new long long[2]{-1, 1};
    T[3] = multiplicarEscalarFraccion(neg, q); // -q
    delete[] neg;
    return T;
}

long long*** productoMatrices2x2(long long*** A, long long*** B) {  //  [A[0]  A[1]] * [B[0]  B[1]]  =  [C[0]  C[1]]
    long long*** C = new long long**[4];                            //  [A[2]  A[3]]   [B[2]  B[3]]     [C[2]  C[3]]
    // C[0] = A[0]*B[0] + A[1]*B[2]
    long long** t0a = karatsuba(A[0], B[0]);
    long long** t0b = karatsuba(A[1], B[2]);
    C[0] = sumaPolyArr(t0a, t0b);
    liberarPolinomio(t0a);
    liberarPolinomio(t0b);
    // C[1] = A[0]*B[1] + A[1]*B[3]
    long long** t1a = karatsuba(A[0], B[1]);
    long long** t1b = karatsuba(A[1], B[3]);
    C[1] = sumaPolyArr(t1a, t1b);
    liberarPolinomio(t1a);
    liberarPolinomio(t1b);
    // C[2] = A[2]*B[0] + A[3]*B[2]
    long long** t2a = karatsuba(A[2], B[0]);
    long long** t2b = karatsuba(A[3], B[2]);
    C[2] = sumaPolyArr(t2a, t2b);
    liberarPolinomio(t2a);
    liberarPolinomio(t2b);
    // C[3] = A[2]*B[1] + A[3]*B[3]
    long long** t3a = karatsuba(A[2], B[1]);
    long long** t3b = karatsuba(A[3], B[3]);
    C[3] = sumaPolyArr(t3a, t3b);
    liberarPolinomio(t3a);
    liberarPolinomio(t3b);
    return C;
}

long long*** halfGCD(long long** U, long long** V) {
/*
INPUT  : dos polinomios racionales U(x) y V(x)
OUTPUT : Matriz 2x2 de polinomios tal que al multiplicarse por el vector [U, V] produce
un nuevo par de polinomios [u', v'] con grado(v') ≤ ⌊(grado(U) + 1)/2⌋.
*/

    long long d = grado(U);
    long long m = (d + 1) / 2;

    if (grado(V) <= m) {
        return identidadMatriz();
    }

    long long*** spU = splitPolynomialArr(U, m);
    long long*** spV = splitPolynomialArr(V, m);
    liberarPolinomio(spU[0]);
    liberarPolinomio(spV[0]);

    long long** UAlto = spU[1];
    long long** VAlto = spV[1];
    long long*** M1 = halfGCD(UAlto, VAlto);

    liberarPolinomio(spU[1]);
    liberarPolinomio(spV[1]);

    long long*** T = new long long**[2];
    T[0] = U;  T[1] = V;
    long long*** M1T = productoMatrizVector(M1, T);
    delete[] T;  // limpia el vector temporal

    long long** polyt = M1T[0];
    long long** polys = M1T[1];

    if (esCero(polys)) {
        liberarVectorPolinomios(M1T);
        return M1;
    }

    long long*** division = dividirPolinomiosRacionales(polyt, polys);
    long long** residuo  = division[1];
    long long** cociente = division[0];

    if (esCero(residuo)) {
        long long*** M2 = matrizTq(cociente);
        liberarVectorPolinomios(division);
        liberarVectorPolinomios(M1T);
        long long*** res = productoMatrices2x2(M2, M1);
        liberarMatrizPolinomios(M2);
        liberarMatrizPolinomios(M1);
        return res;
    }

    // Preparar M2
    long long* v = coefLider(residuo);
    long long** primRes = dividirEscalarFraccion(v, residuo);
    long long** primCos = dividirEscalarFraccion(v, cociente);

    long long*** M2 = matrizTq(primCos);
    liberarPolinomio(primCos);
    long long v_inverso[2] = {v[1], v[0]};
    long long** nuevoM2_2 = multiplicarEscalarFraccion(v_inverso, M2[2]);
    liberarPolinomio(M2[2]);
    M2[2]= nuevoM2_2;

    long long l = 2*m - grado(polys);

    if (l <= 0) {
        liberarVectorPolinomios(division);
        liberarVectorPolinomios(M1T);
        liberarPolinomio(primRes);
        long long*** res = productoMatrices2x2(M2, M1);
        liberarMatrizPolinomios(M2);
        liberarMatrizPolinomios(M1);
        return res;
    }

    // Segunda mitad
    long long*** spS = splitPolynomialArr(polys, l);
    long long*** spRes = splitPolynomialArr(primRes, l);
    long long** supS = spS[1];
    long long** supR = spRes[1];

    liberarPolinomio(spS[0]);
    liberarPolinomio(spRes[0]);

    long long*** M3 = halfGCD(supS, supR);

    liberarPolinomio(spS[1]);
    liberarPolinomio(spRes[1]);

    long long*** temp = productoMatrices2x2(M3, M2);
    long long*** last = productoMatrices2x2(temp, M1);
    liberarMatrizPolinomios(temp);
    liberarVectorPolinomios(division);
    liberarVectorPolinomios(M1T);
    liberarPolinomio(primRes);
    liberarMatrizPolinomios(M3);
    liberarMatrizPolinomios(M2);
    liberarMatrizPolinomios(M1);
    return last;
}
long long*** MGCD(long long** U, long long** V) {
/*
INPUT : dos polinomios U(x) y V(x)
OUTPUT : Matriz 2x2 de polinomios tal que al multiplicarse por el vector [U, V] produce
[g, 0], donde g es el máximo común divisor salvo unidades de U y V en el dominio Q[x]
*/

    long long*** M1 = halfGCD(U, V);     //// matriz 2x2 de polinomios

    long long*** T = new long long**[2];
    T[0] = U;  T[1] = V;
    long long*** M1T = productoMatrizVector(M1, T);
    delete[] T;

    long long** polyt = M1T[0];
    long long** polys = M1T[1];

    if (esCero(polys)) {
        liberarVectorPolinomios(M1T);
        return M1;
    }
    long long*** division = dividirPolinomiosRacionales(polyt, polys);
    long long** residuo  = division[1];
    long long** cociente = division[0];

    if (esCero(residuo)){
        long long*** M2 = matrizTq(cociente);
        liberarVectorPolinomios(division);
        liberarVectorPolinomios(M1T);
        long long*** res = productoMatrices2x2(M2, M1);
        liberarMatrizPolinomios(M2);
        liberarMatrizPolinomios(M1);
        return res;
    }

    long long* v = coefLider(residuo);
    long long** primRes = dividirEscalarFraccion(v, residuo);
    long long** primCos = dividirEscalarFraccion(v, cociente);

    long long*** M2 = matrizTq(primCos);
    liberarPolinomio(primCos);
    long long v_inverso[2] = {v[1], v[0]};
    long long** nuevoM2_2 = multiplicarEscalarFraccion(v_inverso, M2[2]);
    liberarPolinomio(M2[2]);
    M2[2]= nuevoM2_2;

    long long*** M3 = MGCD(polys, primRes);

    long long*** temp = productoMatrices2x2(M3, M2);
    long long*** last = productoMatrices2x2(temp, M1);
    liberarMatrizPolinomios(temp);
    liberarVectorPolinomios(division);
    liberarVectorPolinomios(M1T);
    liberarPolinomio(primRes);
    liberarMatrizPolinomios(M3);
    liberarMatrizPolinomios(M2);
    liberarMatrizPolinomios(M1);

    return last;
}
////////////// PROCESAMIENTO E IMPRESION DE POLINOMIOS //////

long long** polToArr(char pol[]) {
/* INPUT : un string que contiene el polinomio ingresado por el usuario
   OUTPUT: un arreglo de punteros que representa el polinomio que será manipulado en el código */
    long long gradoMax = 0;

    for (int i = 0; pol[i]; i++) {
        if (pol[i] == 'x') {
            if (pol[i + 1] == '^') {
                long long g = strtol(&pol[i + 2], NULL, 10);
                gradoMax = max(gradoMax, g);
            } else {
                gradoMax = max(gradoMax, 1LL);
            }
        }
    }

    long long** coef = creaPolinomio(gradoMax);


    char* ptr = pol;
    while (*ptr) {
        int signo = 1;
        long long numerador = 0, denominador = 1, grado = 0;

        if (*ptr == '+') {
            ptr++;
        } else if (*ptr == '-') {
            signo = -1;
            ptr++;
        }

        char buffer[32];
        int i = 0;
        while (isdigit(*ptr) || *ptr == '/') {
            buffer[i++] = *ptr++;
        }
        buffer[i] = '\0';

        if (i > 0) {
            parseFraccion(buffer, numerador, denominador);
        } else if (*ptr == 'x') {
            numerador = 1;
            denominador = 1;
        }

        if (*ptr == 'x') {
            ptr++;
            if (*ptr == '^') {
                ptr++;
                grado = strtol(ptr, &ptr, 10);
            } else {
                grado = 1;
            }
        } else if (i > 0) {
            grado = 0;
        }

        long long* anterior = coef[grado + 1];
        long long temp[2] = {signo * numerador, denominador};
        coef[grado + 1] = sumarFracciones(anterior, temp);
        delete[] anterior;
    }

    return coef;
}

void parseFraccion(const char* str, long long& numerador, long long& denominador) {
    //Recive un racional en forma de string y lo separa en numerador y denominador
    //si el string representa un entero toma como denominador 1
    const char* slash = strchr(str, '/');
    if (slash) {
        // Extraer numerador
        char temp[32];
        size_t len = slash - str;
        strncpy(temp, str, len);
        temp[len] = '\0';

        numerador = strtoll(temp, nullptr, 10);
        denominador = strtoll(slash + 1, nullptr, 10);
    } else {
        numerador = strtoll(str, nullptr, 10);
        denominador = 1;
    }
}
void imprimirCoef(long long** coef) {//Imprime el arreglo [a0,a1,......,an]
    long long n = grado(coef)+1;     //en formato de polinomio anX^n + .....+ a1X + a0
    bool primero = true;

    for (int i = n; i >= 1; i--) {
        long long grado = i - 1;
        long long num = coef[i][0];
        long long den = coef[i][1];

        if (num == 0) continue; // Omitir términos con coeficiente 0

        // Signo
        if (primero) {
            if (num < 0) cout << "-";
        } else {
            cout << (num < 0 ? " - " : " + ");
        }

        long long absNum = llabs(num);
        if (den == 1) {
            if (absNum != 1 || grado == 0)
                cout << absNum;
        } else {
            cout << "(" << absNum << "/" << den << ")";
        }

        if (grado >= 1) {
            cout << "x";
            if (grado > 1) cout << "^" << grado;
        }

        primero = false;
    }

    if (primero) {
        // Imprime 0 si todos los coeficientes eran 0
        cout << "0";
    }

    //cout << endl;
}
void eliminarEspacios(char* str) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] != ' ') {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}




int main() {
    char resp, eleccion;

    imprimirEncabezado("ALGEBRA DE POLINOMIOS ");
   do {
        char pol1[100], pol2[100];
        menu();
        cin >> eleccion;
        while(!opcionvalida(eleccion)){  //Validamos que lo que escoge el usuario sea una opcion valida
            cout<<"\n\t****Opcion no valida****\n\t  Presione enter e intente de nuevo"<<endl;
            cin.ignore();
            cin.get();
            menu();
            cin>>eleccion;
        }
        cin.ignore();
        if(eleccion!='e'& eleccion!='d'&eleccion!='i'){//separamos las operaciones que necesitan solo un polinomio

            EncabezadoEleccion(eleccion);
            cout << "Ingrese el primer Polinomio  : ";
            cin.getline(pol1, 100);
            cout << "Ingrese el segundo Polinomio : ";
            cin.getline(pol2, 100);

            eliminarEspacios(pol1);
            eliminarEspacios(pol2);

            long long** U = polToArr(pol1);
            long long** V = polToArr(pol2);


            switch (eleccion) {
                case 's': {
                    long long** suma = sumaPolyArr(U,V);
                    cout << "U(x) : ";
                    imprimirCoef(U);
                    cout <<endl<< "V(x) : ";
                    imprimirCoef(V);
                    cout <<endl<< endl;
                    cout << "U(x)+V(x) : ";
                    imprimirCoef(suma);
                    cout<<endl;
                    liberarPolinomio(suma);
                    break;
                }
                case 'r': {
                    long long neg[2]={-1,1};
                    long long** restemp = multiplicarEscalarFraccion(neg,V);
                    long long** resta = sumaPolyArr(U, restemp);
                    cout << "U(x) : ";
                    imprimirCoef(U);
                    cout <<endl<<"V(x) : ";
                    imprimirCoef(V);
                    cout <<endl<<endl;
                    cout << "U(x)-V(X): ";
                    imprimirCoef(resta);
                    cout<<endl;
                    liberarPolinomio(restemp);
                    liberarPolinomio(resta);
                    break;
                }
                case 'm': {
                    long long** producto = karatsuba(U,V);
                    cout << "U(x) : ";
                    imprimirCoef(U);
                    cout <<endl<< "V(x) : ";
                    imprimirCoef(V);
                    cout <<endl<<endl;
                    cout << "U(x)*V(x): ";
                    imprimirCoef(producto);
                    cout<<endl;
                    liberarPolinomio(producto);
                    break;
                }
                case '/': {
                    cout <<endl<< "U(x) : ";
                    imprimirCoef(U);
                    cout <<endl<<"V(x) : ";
                    imprimirCoef(V);
                    cout <<endl<<endl;
                    long long*** division = dividirPolinomiosRacionales(U,V);
                    cout<<"U(x)= Q(X)*V(x) + R(x)"<<endl;
                    cout<<"Q(x) : ";
                    imprimirCoef(division[0]);
                    cout<<endl<<"R(x) : ";
                    imprimirCoef(division[1]);
                    cout<<endl;
                    liberarVectorPolinomios(division);
                    break;
                }
                case 'g': {
                    cout<<"U(x) : ";
                    imprimirCoef(U);
                    cout<<endl<<"V(x) : ";
                    imprimirCoef(V);
                    long long*** reshgc;
                    if(grado(U)>=grado(V)){
                        reshgc=MGCD(U, V);
                    }else{
                        reshgc=MGCD(V, U);
                    }
                    long long** s=reshgc[0];
                    long long** t=reshgc[1];

                    long long** AU = karatsuba(s, U);
                    long long** BV = karatsuba(t, V);
                    long long** Suma = sumaPolyArr(AU, BV);
                    cout<<endl<<endl<<"MCD(U(x),V(x)) = S(x)*U(x) + T(X)*V(x)"<<endl<<endl;
                    cout<<"MCD(U,V) : ";
                    imprimirCoef(Suma);
                    cout<<endl<<"Coeficientes de Bezout :"<<endl;
                    cout<<"S(X) : ";
                    imprimirCoef(s);
                    cout<<endl<<"T(X) : ";
                    imprimirCoef(t);
                    cout<<endl;
                    liberarVectorPolinomios(reshgc);
                    liberarPolinomio(AU);
                    liberarPolinomio(BV);
                    liberarPolinomio(Suma);
                    break;
                }
                default: cout << "\n\t Eleccion invalida. Intente de nuevo.\n";
            }

            liberarPolinomio(U);
            liberarPolinomio(V);
        }
        else{
            switch (eleccion) {
                case 'e': {
                    imprimirEncabezado("EVALUAR POLINOMIO");
                    char p[100], x[50];
                    cout << "Ingrese el Polinomio: P(x) = ";
                    cin.getline(p, 100);
                    cout << "Ingrese el valor de x: ";
                    cin.getline(x, 50);
                    eliminarEspacios(p);
                    long long** polinomio = polToArr(p);
                    long long* res =evaluar(polinomio,x);
                    cout<<endl;
                    cout<<"P("<<x<<") = ";
                    if(res[1]==1){
                        cout<<res[0];
                    }else{
                        cout<<res[0]<<"/"<<res[1];
                    }
                    liberarPolinomio(polinomio);
                    delete[]res;
                    break;
                }
                case 'd': {
                    imprimirEncabezado("DERIVAR POLINOMIO");
                    char p[100];
                    cout << "Ingrese el Polinomio: P(x) = ";
                    cin.getline(p, 100);
                    eliminarEspacios(p);
                    long long** pol= polToArr(p);
                    long long** dxpol = derivarPolinomio(pol);
                    cout<<"P(x) : ";
                    imprimirCoef(pol);
                    cout<<endl<<endl<<"(d/dx)P(x) = ";
                    imprimirCoef(dxpol);
                    cout<<endl;
                    liberarPolinomio(pol);
                    liberarPolinomio(dxpol);
                    break;
                }
                case 'i': {
                    imprimirEncabezado("INTEGRAR POLINOMIO");
                    char p[100];
                    cout << "Ingrese el Polinomio: P(x) = ";
                    cin.getline(p, 100);
                    eliminarEspacios(p);
                    long long** pol= polToArr(p);
                    long long** inpol= integrarPolinomio(pol);
                    cout<<"P(x) : ";
                    imprimirCoef(pol);
                    cout<<endl<<endl<<"Integral(P(x)) = ";
                    imprimirCoef(inpol);
                    cout<<" + C"<<endl;
                    liberarPolinomio(pol);
                    liberarPolinomio(inpol);
                    break;
                }
                default : break;
            }
        }
        cout<<endl;
        nuevaoperacion();
        cin >> resp;
        while (resp != 's' && resp != 'n') {
            cout<<"\n\t****Opcion no valida****\n\t  Presione enter e intente de nuevo"<<endl;
            cin.ignore();
            cin.get();
            nuevaoperacion();
            cin >> resp;
        }
        cin.ignore();
    } while (resp == 's');

    imprimirEncabezado("HASTA PRONTO");
    return 0;
}

