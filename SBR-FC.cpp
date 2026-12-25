#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <algorithm>
#include <cmath>
#include <regex>


using namespace std;

//STRUCTS: Para almacenar toda la informacion leida de los ficheros utilizamos struct para la BH y BC
//BH: Contiene el struct principal, y otro donde almacena información de cada hecho
struct Hecho {
    string hecho;   //Nombre del hecho
    double fc;      //FC del hecho
};

struct BH {
    int numero_hechos;  
    Hecho* hechos;  //Array dinámico con todos los hechos (aún no conocemos el número exacto)
    string Objetivo;  
};


//BC: Contiene el struct principal, y otro donde almacena información de cada regla
struct Regla {
    string regla;   //Número de regla
    string* antecedentes;   //Array dinámico con todos los antecedentes (aún no conocemos el número exacto)
    int num_antecedentes;
    bool y; //Indica si contiene y (sino contendra "o", o habrá un solo antecedente)
    string consecuencia;
    double fc;  //FC de la regla
};

struct BC {
    int numero_reglas; 
    Regla* reglas;  //Array dinámico con todas las reglas (aún no conocemos el número exacto)
};


//CC: Contiene un struct con las reglas que tienen la meta (objetivo) como consecuente
struct Reglasadecuadas {
    int* reglas; //Array dinámico con los números de las reglas (aún no conocemos el número exacto)
    int tamano;     //Tamaño del array
};

//MINUSCULAS: Función para que cuando se le pase un string lo convierta en minusculas
string minusculas(string palabra) {
    for (int i = 0; i < palabra.length(); i++) {
        if (palabra[i] >= 'A' && palabra[i] <= 'Z') {
            //A cualquier letra mayuscula que se le sume 32 (espacio en caracter) se convierte en minuscula
            palabra[i] = palabra[i] + ' ';
        }
    }
    return palabra;
}

//COMPROBACIÓN: Funciones para leer los archivos BC y BH y comprobar que siguen la estructura adecuada para poder leerlos a través de expresiones regulares
//Validar BC
bool ValidarBC(string nombre_BC) {

    //Abrimos el archivo BC
    ifstream archivo(nombre_BC);

    //Comprobamos que se puede leer el archivo
    if (!archivo.is_open()) {
        cout << "ERROR: No se ha podido leer BC " << nombre_BC << endl;
        return false;
    }

    //Leemos el archivo
    string linea;

    //Leemos primera linea que contiene número de reglas y comprobamos que sigue el formato
    regex numero("[0-9]+"); //Creamos la expresión regular adecuada
    getline(archivo, linea);
    if (!regex_match(linea, numero)) {
        cout << "ERROR: Formato incorrecto de la linea 1 de " << nombre_BC << endl;
        return false;
    }
    
    int numero_reg = stoi(linea);
   
    //Leemos todas las reglas y observamos que todas tienen el formato correcto
    regex regla("(R|r)[0-9]+:\\s(S|s)(I|i)\\s(\\w|-)+((\\s(o|O)\\s(\\w|-)+)*|(\\s(y|Y)\\s(\\w|-)+)*)\\s(E|e)(N|n)(T|t)(O|o)(N|n)(C|c)(E|e)(S|s)\\s(\\w|-)+, (F|f)(C|c)=(0\\.[0-9]+|-0\\.[0-9]+|-1\\.0|1\\.0|1|0|-1)"); //Creamos la expresión regular adecuada (\\ porque si no se cree que es '\')
    for (int i = 0; i < numero_reg; i++) {
        getline(archivo, linea);    //Leemos la línea
        if (!regex_match(linea, regla)) {
            cout << "ERROR: Formato incorrecto de la linea " << i + 2 << " de " << nombre_BC << endl;
            return false;
        }
    }
    return true;
}


//Validar BH
bool ValidarBH(string nombre_BH) {

    //Abrimos el archivo BH
    ifstream archivo(nombre_BH);

    //Comprobamos que se puede leer el archivo
    if (!archivo.is_open()) {
        cout << "ERROR: No se ha podido leer BH " << nombre_BH << endl;
        return false;
    }

    //Leemos el archivo
    string linea;

    //Leemos primera linea que contiene número de hechos y comprobamos que sigue el formato
    regex numero("[0-9]+"); //Creamos la expresión regular adecuada
    getline(archivo, linea);
    if (!regex_match(linea, numero)) {
        cout << "ERROR: Formato incorrecto de la linea 1 de " << nombre_BH << endl;
        return false;
    }

    int numero_hech = stoi(linea);

    //Leemos todos las hechos y observamos que todas tienen el formato correcto
    regex hecho("(\\w|-)+, (F|f)(C|c)=(0\\.[0-9]+|-0\\.[0-9]+|-1\\.0|1\\.0|1|0|-1)"); //Creamos la expresión regular adecuada (\\ porque si no se cree que es '\')
    for (int i = 0; i < numero_hech; i++) {
        getline(archivo, linea);    //Leemos la línea
        if (!regex_match(linea, hecho)) {
            cout << "ERROR: Formato incorrecto de la linea " << i + 2 << " de " << nombre_BH << endl;
            return false;
        }
    }

    //Leemos la palabra Objetivo
    regex objetivo_letra("(O|o)(B|b)(J|j)(E|e)(T|t)(I|i)(V|v)(O|o)"); //Creamos la expresión regular adecuada
    getline(archivo, linea);
    if (!regex_match(linea, objetivo_letra)) {
        cout << "ERROR: Formato incorrecto de la linea " << numero_hech+2 << " de " << nombre_BH << endl;
        return false;
    }

    //Leemos el objetivo al que queremos llegar
    regex objetivo("(\\w|-)+"); //Creamos la expresión regular adecuada
    getline(archivo, linea);
    if (!regex_match(linea, objetivo)) {
        cout << "ERROR: Formato incorrecto de la linea " << numero_hech + 3 << " de " << nombre_BH << endl;
        return false;
    }

    return true;
}



//LECTURA: Funciones para leer los archivos BC y BH, y almacenarlos en los structs creados
//Leer BC
BC leerBC(string nombre_BC) {
    //Declaramos BC
    BC bc;
    bc.numero_reglas = 0;
    bc.reglas = nullptr;

    //Abrimos el archivo BC
    ifstream archivo(nombre_BC);

    //Leemos el archivo y asignamos al struct el dato correspondiente
    string linea;
    //Leemos primera linea que contiene número de reglas (transformamos string a número)
    getline(archivo, linea);    
    bc.numero_reglas = stoi(linea); 

    //Leemos todas las lineas necesarias hasta tener almacenados todos los datos de cada regla
    bc.reglas = new Regla[bc.numero_reglas]; //Creamos array 
    for (int i = 0; i < bc.numero_reglas; i++){
        getline(archivo, linea);    //Leemos la línea
        istringstream iss(linea);   //Convertimos la linea para poder leerla por partes

        //Declaramos variables
        string nosirve;
        string enunciado;
        string factor;

        //Almacenamos elementos
        getline(iss, bc.reglas[i].regla, ':'); //Almacenamos la regla (hasta :)
        getline(iss, enunciado, ','); //Almacenamos el enunciado (hasta ,)
        getline(iss, nosirve, '='); //Como FC no empieza hasta después de = quitamos esa parte
        getline(iss, factor); //Almacenamos factor en forma de string
        bc.reglas[i].fc = stod(factor); //Convertimos el string a double

        //Recorremos el enunciado palabra por palabra y sacamos los datos necesarios
        //Almacenamos si los antecedentes tienen conjunción y el número de antecedentes
        istringstream iss_en(enunciado);
        string palabra;
        int contador = 0;
        bc.reglas[i].y = false;
        while (iss_en >> palabra) { 
            //Almacenamos si los antecedentes tienen conjunción
            if (minusculas(palabra) == "y" || minusculas(palabra) == "o") {
                if (minusculas(palabra) == "y") {
                    bc.reglas[i].y = true;
                }
                contador++;
            }
        }
        //Almacenamos el número de antecedentes
        bc.reglas[i].num_antecedentes = contador + 1;

        //Volvemos a recorrer el enunciado y almacenamos los antecedentes y la consecuencia
        bc.reglas[i].antecedentes = new string[bc.reglas[i].num_antecedentes]; //Creamos array 
        istringstream iss_en2(enunciado);
        int num_ant=0;
        while (iss_en2 >> palabra) {
            //Almacenamos el antecedente
            if (minusculas(palabra) != "si" && num_ant < contador+1 && minusculas(palabra) != "y" && minusculas(palabra) != "o") {
                bc.reglas[i].antecedentes[num_ant] = palabra;
                num_ant++;
            }

            //Almacenamos la consecuencia
            if (minusculas(palabra) != "entonces" && num_ant == contador+1 && minusculas(palabra) != "y" && minusculas(palabra) != "o") {
                bc.reglas[i].consecuencia = palabra;
            }
        }
    }

    //Una vez asignados todos los datos al struct lo devolvemos
    return bc;
 }


//Leer BH
BH leerBH(string nombre_BH, int numero_reglas, int antecedentes) {
    //Declaramos BH
    BH bh;
    bh.numero_hechos = 0;
    bh.hechos = nullptr;

    //Abrimos el archivo BH
    ifstream archivo(nombre_BH);

    //Leemos el archivo y asignamos al struct el dato correspondiente
    string linea;
    //Leemos primera linea que contiene número de hechos (transformamos string a número)
    getline(archivo, linea);
    bh.numero_hechos = stoi(linea);

    //Leemos todas las lineas necesarias hasta tener almacenados todos los datos de cada hecho
    bh.hechos = new Hecho[bh.numero_hechos+ numero_reglas +antecedentes+1]; //Creamos array (le añadimos + numero_reglas porque luego cada vez que se verifique habra que añadir la meta a BH y + antecedentes porque también se pueden añadir antecedentes cuando la CC esta vacia )
    for (int i = 0; i < bh.numero_hechos; i++) {
        getline(archivo, linea);    //Leemos la línea
        istringstream iss(linea);   //Convertimos la linea para poder leerla por partes

        //Declaramos variables
        string nosirve;
        string factor;

        //Almacenamos elementos
        getline(iss, bh.hechos[i].hecho, ','); //Almacenamos hecho (hasta ,)
        getline(iss, nosirve, '='); //Como FC no empieza hasta después de = quitamos esa parte
        getline(iss, factor); //Almacenamos factor en forma de string
        bh.hechos[i].fc = stod(factor); //Convertimos el string a double
    }

    getline(archivo, linea);    //Leemos la línea pero contiene solo la palabra objetivo (no la necesitamos)
    getline(archivo, linea);    //Leemos la línea que contiene un string con el objetivo
    bh.Objetivo = linea;

    //Una vez asignados todos los datos al struct lo devolvemos
    return bh;
}



//LIBERAR: Funciones liberar los arrays dinámicos de BC y BH
//Liberar BC
void liberarBC(BC& bc) {
    //Liberamos los antecedentes de cada regla
    for (int i = 0; i < bc.numero_reglas; i++) {
        delete[] bc.reglas[i].antecedentes;
    }

    //Liberamos las reglas
    delete[] bc.reglas;
}

//Liberar BH
void liberarBH(BH& bh) {
    delete[] bh.hechos;
}



//FUNCIONES AUXILIARES: Usamos distintas funciones para simplificar algunos procedimientos para las funciones principales (verificar y encadenamiento_haciaatras)
//CONTENIDA: Indica si la Meta se encuentra entre los hechos de BH y devuelve el factor del hecho
double Contenida(string Meta, BH bh) {
    for (int i = 0; i < bh.numero_hechos; i++) {
        if (Meta == bh.hechos[i].hecho) {
            return bh.hechos[i].fc;
        }
    }
    return -2;  //Si Contenida = -2 significa que no ha encontrado la meta entre los hechos
}

//AÑADIR: Una vez calculado el fc de la meta, con esta función se añade un nuevo hecho en la BH junto con su factor
void Anadir(string Meta, double fc, BH &bh) {
    bh.hechos[bh.numero_hechos].hecho = Meta;
    bh.hechos[bh.numero_hechos].fc = fc;
    bh.numero_hechos++;
}

//EQUIPARAR: Compara todas las reglas y guarda el número (sin la R y empezando en 0) de aquellas que contienen la meta como consecuente
Reglasadecuadas Equiparar(string Meta, BC bc) {
    //Inicializamos variables
    Reglasadecuadas CC;
    CC.reglas = new int[bc.numero_reglas];
    CC.tamano = 0;

    //Recorremos todas las reglas hasta encontrar alguna que tenga como consecuente la Meta
    for (int i = 0; i < bc.numero_reglas; i++) {
        if (bc.reglas[i].consecuencia == Meta) {
            CC.reglas[CC.tamano] = i;
            CC.tamano++;
        }
    }
    return CC;
}

//FC_ANTECEDENTES: Creamos array del factor de cada antecedente de una regla
double* fc_antecedentes(BH bh, BC bc, int num_antecedentes, int R) {
    double* fc_anteced = new double[num_antecedentes];
    for (int i = 0; i < num_antecedentes; i++) {
        for (int j = 0; j < bh.numero_hechos;j++) {
            if (bc.reglas[R].antecedentes[i] == bh.hechos[j].hecho) {
                fc_anteced[i] = bh.hechos[j].fc;
            }
        }
    }
    return fc_anteced;
}

//CALCULAR FC DEPENDIENDO DE CADA CASO
//CASO 1: Cuando hay varios antecedentes unidos por conjunción o disyunción
double fc_caso1(int numero_regla, BC bc, double* fc_antecedentes) {

    //Si es solo uno devolvemos su fc
    double fc= fc_antecedentes[0];

    if (bc.reglas[numero_regla].y > 0) {
        //Si es una conjunción se aplica la fórmula: FC(A^B) = min(FC(A),FC(B)) 
        for (int i = 0; i < bc.reglas[numero_regla].num_antecedentes; i++) {
            fc = min(fc, fc_antecedentes[i]);
        }
    }else {
        //Si es una disyunción se aplica la fórmula: FC(AvB) = max(FC(A),FC(B)) 
        for (int i = 0; i < bc.reglas[numero_regla].num_antecedentes; i++) {
            fc = max(fc, fc_antecedentes[i]);
        }
    }

    return fc;
}

//CASO 2: Cuando tenemos varias reglas con el mismo consecuente
double fc_caso2(double fc_regla1, double fc_regla2) {
    double fc;
    if (fc_regla1 > 0 && fc_regla2 > 0) {
        //Si las 2 reglas (tras hacer CASO 3) tienen un fc positivo se usa la siguiente fórmula: FC(C) = FC(C_R1)+FC(C_R2)*(1-FC(C_R1))
        fc = fc_regla1 + fc_regla2 * (1 - fc_regla1);
    }
    else if (fc_regla1 < 0 && fc_regla2 < 0) {
        //Si las 2 reglas (tras hacer CASO 3) tienen un fc negativo se usa la siguiente fórmula: FC(C) = FC(C_R1)+FC(C_R2)*(1+FC(C_R1))
        fc = fc_regla1 + fc_regla2 * (1 + fc_regla1);
    }else {
        if ((1 - min(abs(fc_regla1), abs(fc_regla2))) == 0) {
            //Si el denominador del Caso 2 vale 0 fc=0
            fc = 0;
        }else {
            //Si las 2 reglas (tras hacer CASO 3) tienen un fc positivo y otro negativo se usa la siguiente fórmula: FC(C) = (FC(C_R1)+FC(C_R2))/(1-min(|FC(C_R1)|, |FC(C_R2)|)
            fc = (fc_regla1 + fc_regla2) / (1 - min(abs(fc_regla1), abs(fc_regla2)));
        }
    }

    return fc;
}

//CASO 3: Cuando tenemos el factor del antecedente (tras hacer el CASO 1) y el de la regla
double fc_caso3(double fc_antece, BC bc, int numero_regla) {
    //Usamos la fórmula: FC(C) = FC(R) * max(0, FC(A))
    return bc.reglas[numero_regla].fc * max(0.0, fc_antece);
}



//FUNCIONES ESCRITURA: Necesitamos algunas funciones auxiliares para escribir ciertos arrays
//IMPRIMIR CC
void imprimir_CC(ofstream& salida, Reglasadecuadas CC) {
    salida << "CC={ ";
    if (CC.tamano == 0) {
        salida << "}" << endl;
    }else {
        for (int i = 0; i < CC.tamano - 1; i++) {
            salida << "R" << CC.reglas[i] + 1 << ",";
        }
        salida << "R" << CC.reglas[CC.tamano - 1] + 1 << " }" << endl;
    }
}

//IMPRIMIR NuevasMetas
void imprimir_NuevasMetas(ofstream& salida, string* NuevasMetas, int num_NM) {
    salida << "NuevasMetas={ ";
    if (num_NM == 0) {
        salida << "}" << endl;
    }
    else {
        for (int i = 0; i < num_NM - 1; i++) {
            salida << NuevasMetas[i] << ",";
        }
        salida << NuevasMetas[num_NM - 1] << " }" << endl;
    }
}

//IMPRIMIR BH
void imprimir_BH(ofstream& salida, BH bh) {
    salida << "BH={ ";
    if (bh.numero_hechos == 0) {
        salida << "}";
    }
    else {
        for (int i = 0; i < bh.numero_hechos - 1; i++) {
            salida << bh.hechos[i].hecho << ",";
        }
        salida << bh.hechos[bh.numero_hechos - 1].hecho << " }";
    }
}

//IMPRIMIR \t (tabulador)
void tabular(ofstream& salida, int numero) {
    for (int i = 0; i < numero; i++) {
        salida << "\t";
    }
}

//IMPRIMIR CASO 1
void imprimir_caso1(ofstream& salida, BC bc, int numero_regla, double fc) {
    //Elegimos si es una conjunción o disyunción
    string uni;
    if (bc.reglas[numero_regla].y) {
        uni = " y ";
    }
    else {
        uni = " o ";
    }

    salida << "Caso 1: ";
    for (int i = 0; i < bc.reglas[numero_regla].num_antecedentes - 1; i++) {
        salida << bc.reglas[numero_regla].antecedentes[i] << uni;
    }
    salida << bc.reglas[numero_regla].antecedentes[bc.reglas[numero_regla].num_antecedentes - 1] << ", FC=" << fc << endl;
}


//FUNCIONES PRINCIPALES: Son las que realizan todos los pasos para lograr el encadenamiento hacia atrás 
//VERIFICAR: Realiza todos los pasos necesarios para poder calcular el FC final de la meta
double Verificar(string Meta, BH& bh, BC bc, ofstream& salida, int numero_tab) {
    double contenida_factor = Contenida(Meta, bh);
    if (contenida_factor>=-1.0 && contenida_factor<=1.0) {
     //si Contenida(Meta,BH) entonces devolver Verdadero (si la meta ya esta en la bh devolvemos el factor y acabamos)
        tabular(salida, numero_tab);
        salida << "Verificar( " << Meta << ", ";
        imprimir_BH(salida, bh);
        salida << " ) -> FC=" << contenida_factor << endl;
        return contenida_factor;
    }else {
    //si no
        //Imprimir Verificar(Meta, BH={})
        tabular(salida, numero_tab);
        salida << "Verificar( " << Meta << ", ";
        imprimir_BH(salida, bh);
        salida << " )" << endl;

        //Inicializamos variables
        Reglasadecuadas CC;
        double fc_meta = 0;
        bool primera = true; //Nos servira para saber si es la primera regla con el mismo consecuente o no
        
        //CC=Equiparar(Consecuentes(BC),Meta) (almacenemos aquellos que tengan como consecuente la regla)
        CC = Equiparar(Meta, bc);
        tabular(salida, numero_tab);
        imprimir_CC(salida, CC);

        //mientras NoVacio(CC)
        while (CC.tamano != 0){
            //R=Resolver(CC) (indicamos que regla vamos a resolver, es decir, a calcular su fc final)
            int R = CC.reglas[CC.tamano - 1];
            tabular(salida, numero_tab);
            salida << "R={ R" << R + 1 << " }" << endl;

            //Elimnar(R,CC) (para eliminarlo simplemente reducimos el tamaño del array)
            CC.tamano--;
            tabular(salida, numero_tab);
            salida << "Eliminar R" << R + 1 << " -> ";
            imprimir_CC(salida, CC);

            //NuevasMetas=ExtraerAntecedentes(R) (recorremos todos los antecedentes y se lo asignamos a NuevasMetas)
            int num_antecedentes = bc.reglas[R].num_antecedentes;
            string* NuevasMetas = new string[num_antecedentes];
            for (int i = 0; i < num_antecedentes; i++) {
                NuevasMetas[i] = bc.reglas[R].antecedentes[i];
            }
            //Imprimir NuevasMetas={}
            tabular(salida, numero_tab);
            imprimir_NuevasMetas(salida, NuevasMetas, num_antecedentes);

            //mientras noVacio(NuevasMetas)
            int num_NM = num_antecedentes;
            while (num_NM != 0) {
                //Nmet=SeleccionarMeta(NuevasMetas) (selecciona una de todas las nuevas metas)
                string Nmet = NuevasMetas[num_NM -1];
                //Imprimir Meta=
                tabular(salida, numero_tab+1);
                salida << "Meta=" << Nmet << endl;

                //Eliminar(Nmet,NuevasMetas) (eliminamos igual que hemos hecho antes)
                num_NM--;
                tabular(salida, numero_tab+1);
                imprimir_NuevasMetas(salida, NuevasMetas, num_NM);

                //Verificado=VERIFICAR(NMet,BH) (realizamos una llamada recursiva para volver a calcular el FC)
                Verificar(Nmet, bh, bc, salida, numero_tab+1);
            }

            //Array para guardar el fc de cada antecedente
            double* fc_ant= fc_antecedentes(bh, bc, num_antecedentes, R);

            //Imprimir regla activada
            tabular(salida, numero_tab);
            salida << "R" << R + 1 << " (regla activada)" << endl;

            //CALCULAMOS FC PARA LA REGLA SELECCIONADA
            //CASO 1 (solo imprime si hay más de un argumento)
            double fc_comb_ant = fc_caso1(R, bc, fc_ant);
            if (num_antecedentes > 1) {
                tabular(salida, numero_tab + 1);
                imprimir_caso1(salida, bc, R, fc_comb_ant);
            }

            //CASO 3
            double fc_regla = fc_caso3(fc_comb_ant, bc, R);
            tabular(salida, numero_tab+1);
            salida << "Caso 3: " << Meta << ", FC=" << fc_regla << endl;

            if (primera==true) {
            //En este caso como solo hay una regla:
                fc_meta = fc_regla;     //El fc de la meta pasa a ser el de la regla
                primera = false;    //La siguiente ya no será la primera
            }else {
            //Si hay varias reglas con el mismo consecuente aplicamos CASO 2 (fc_meta=fc regla anterior y fc_regla=fc regla actual)
                fc_meta = fc_caso2(fc_meta, fc_regla);
                tabular(salida, numero_tab);
                salida << "Caso 2: " << Meta << ", FC=" << fc_meta << endl;
            }

            //LIBERAMOS ARRAY DINÁMICOS
            delete[] NuevasMetas;
            delete[] fc_ant;
        }
        //LIBERAMOS ARRAY DINÁMICOS
        delete[] CC.reglas;

        //Añadir(Meta, BH) (guarda en el bh la meta y el fc que acabamos de calcular)
        Anadir(Meta, fc_meta, bh);
        tabular(salida, numero_tab);
        imprimir_BH(salida, bh);
        salida << endl;

        //Devolvemos el FC final
        return fc_meta;
    }
}

//ENCADENAMIENTO HACIA ATRÁS: Simplemente llama a la función Verificar pero le pasa el objetivo que hay en BH. Simplifica muchisimo el código ya que una vez leidos los archivos solo habra que llamar esta función para que realice el código
double encadenamiento_haciaatras(BH& bh, BC bc, ofstream& salida) {
    return Verificar(bh.Objetivo, bh, bc, salida, 0);
}

int main(int argc, char* argv[]){
    //COMPROBACIÓN: Se han introducido el número de argumentos necesarios
    if (argc < 3) {
        cout << "ERROR: Formato y numero de argumentos incorrectos" << endl;
        cout << "SBR-FC.exe <nombre fichero BC> <nombre fichero BH> <nombre fichero BH2> ..." << endl;
        return 1;
    }
    else {
        string nombre_BC = argv[1];

        //Comprobamos que no tenga ningun error de formato o al abrir el fichero
        bool FormatoBC = ValidarBC(nombre_BC);

        if (FormatoBC == false) {
            return 1;
        }

        //Leemos bc
        BC bc = leerBC(nombre_BC);

        //Calculamos número total de antecedentes
        int antecedentes = 0;
        for (int i = 0; i < bc.numero_reglas; i++) {
            antecedentes += bc.reglas[i].num_antecedentes;
        }

        //Recorremos todas las BH
        for (int k = 2; k < argc; k++) {
            string nombre_BH = argv[k];

            //Comprobamos que no tenga ningun error de formato o al abrir el fichero
            bool FormatoBH = ValidarBH(nombre_BH);

            if (FormatoBH == false) {
                //Liberamos bc (leída antes)
                liberarBC(bc);
                return 1;
            }
            else {
                //Leemos bh
                BH bh = leerBH(nombre_BH, bc.numero_reglas, antecedentes);

                //Creamos fichero de salida
                string nombre_sal = "Salida_" + nombre_BC + "_" + nombre_BH + ".txt";
                ofstream salida(nombre_sal);

                //Imprimir los datos iniciales
                salida << "Base de Conocimiento: " << nombre_BC << endl;
                salida << "Base de Hechos: " << nombre_BH << endl;
                salida << "Objetivo: " << bh.Objetivo << endl;
                salida << endl;

                //Imprimimos resultado
                double fc_final = encadenamiento_haciaatras(bh, bc, salida);
                salida << endl;
                salida << "Objetivo " << bh.Objetivo << ", FC=" << fc_final << endl;

                //Cerramos el fichero
                salida.close();
                cout << "Resultado guardado correctamente en el archivo " << nombre_sal << endl;

               //Liberamos bh
                liberarBH(bh);
            }
        }
        //Liberamos bc
        liberarBC(bc);
    }
    return 0;
}
