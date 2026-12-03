#include <cstdlib>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <string>
#include<vector>
using namespace std;

int Menu() {
	int opc = 0;
	while (opc < 1 || opc > 10) {
		system("cls"); // Limpia la pantalla de la consola
		cout << "MENU" << endl;
		cout << "\t1. Mostrar fecha con distintos formatos" << endl;
		cout << "\t2. Leer nombres de fichero y mostrar por pantalla" << endl;
		cout << "\t3. Ordenar nombres leidos y mostrar por pantalla" << endl;
		cout << "\t4. Añadir Central" << endl;
		cout << "\t5. Añadir mantenimiento" << endl;
		cout << "\t6. Mostrar informacion" << endl;
		cout << "\t7. Grabar datos en fichero" << endl;
		cout << "\t8. Ajustar potencia de una central" << endl;
		cout << "\t9. Ajustar potencia del sistema" << endl;
		cout << "\t10. Salir" << endl;
		cout << " Opcion: ";
		cin >> opc;
	}
	return opc;
};
int Menu2() {
	int opc = 0;
	while (opc < 1 || opc > 2) {
		cout << "\nSUB MENU" << endl;
		cout << "\t1. Añadir central Eolica" << endl;
		cout << "\t2. Añadir central de Gas" << endl;
		cout << " Opcion: ";
		cin >> opc;
		cout << endl;
	}
	return opc;
};
int Menu3() {
	int opc = 0;
	while (opc < 1 || opc > 3) {
		cout << "\nSUB MENU" << endl;
		cout << "\t1. Mostrar centrales Eolicas" << endl;
		cout << "\t2. Mostrar centrales de Gas" << endl;
		cout << "\t3. Mostrar todas las centrales" << endl;
		cout << " Opcion: ";
		cin >> opc;
		cout << endl;
	}
	return opc;
};


////////////////////////////////////////////////FUNCIONES/////////////////////////////////////////////////////////////////////////////////////////



vector<string> LeerDeFichero(ifstream& f) { //prototipo de Leer Fichero -> Funcion de leer fichero
	vector<string> v;
	string linea;
	while(getline(f,linea)) //linea entera con espacios
		if (linea != "") {
			v.push_back(linea);
		}
	return v;
}

void mostrarNombres(vector<string> names) //la entrada es el fichero ya leido "names"
{
	for (int i = 0; i < names.size(); i++) {
			cout << i << " " << names[i] << endl;
	}
}

// Añadir clase Fecha en un namespace
namespace EUR {
	class Fecha {
		int d, m, a; //crear clase fecha y dentro de esta int d,m,a
	public:
		Fecha(int x = 1, int y = 1, int z = 2000) {
			d = x; m = y; a = z;
		}
		void prt(ostream& o = cout) {
			o << a << "-" << m << "-" << d;
		}
	};
}
namespace Internacional {
	class Fecha {
		int d, m, a; //crear clase fecha y dentro de esta int d,m,a
	public:
		Fecha(int x = 1, int y = 1, int z = 2000) {
			d = x; m = y; a = z;
		}
		void prt(ostream& o = cout) {
			o << d << "-" << m << "-" << a;
		}
	};
}
using namespace EUR;
struct mantenimiento {
	Fecha fecha;
	string tarea;
};


////////////////////////////////////////////////CENTRALES/////////////////////////////////////////////////////////////////////////////////////////



class Central {
	string nombre_ID;
	double coste_base; // Costes fijos de generación por MWh
protected:
	vector <double> potencia; // En esta variable se almacena la potencia unitaria de cada elemento de la Central
	vector <double> carga; // En esta variable se almacena la carga de cada elemento de la Central(0 = descativado, 1 = maxima potencia)
public:
	vector<mantenimiento> historialMantenimiento;
public:
	Central(string _nombre_ID = "", double _coste_base = 0) {
		nombre_ID = _nombre_ID; coste_base = _coste_base;
	}
	void show_info();
	double CalcularPotenciaTotal();
	double CalcularPotenciaMaxima();
	bool AjustarCargaPotenciaObjetivo(double p);
	// GrabarEnFichero
	// Añada otras funciones si es necesario

};
class Eolica : public Central {
public:
	Eolica(string _nombre_ID = "", double _coste_base = 0) :Central("EOLICA" + _nombre_ID, _coste_base) {};
	void AddTurbina(double p) {
		potencia.push_back(p); carga.push_back(0);
	};
	
};
class EolicaOffshore : public Eolica {
public:
	EolicaOffshore(string _nombre_ID = "", double _coste_base = 0) :Eolica("Offshore" + _nombre_ID, _coste_base) {};
	// Añada otras funciones si es necesario
};
class Gas : public Central {
	double precio_gas; // En € por tonelada
	double consumo_gas; // En toneladas por MWh
public:
	Gas(string _nombre_ID = "", double _coste_base = 0, double _precio_gas = 0, double
		_consumo_gas = 0);
	void AddTurbinaGas(double p);
	// Añada otras funciones si es necesario
};


////////////////////////////////////////////////MAIN/////////////////////////////////////////////////////////////////////////////////////////

void main() {
	Eolica* listEolicas[100]; //Si lo desea puede utilizar vector<Eolica*>
	Gas* listGas[100]; //Si lo desea puede utilizar vector<Gas*>
	Central* list[200]; //Si lo desea puede utilizar vector<Planta*>
	int contE = 0; // Contador de centrales eólicas
	int contG = 0; // Contador de centrales de gas
	int cont = 0; // Contador de centrales
	int opc2 = 0, opc = 0, k = 0, otra=0;
	bool flag = 0, flag2 = 0;
	double c,p;
	vector<string> names; // Vector con nombres disponibles para las centrales
	while (opc != 10) {
		opc = Menu();
		if (opc == 1) {
			cout << "\nUso de namespaces: " << endl;
			int d, y, m;
			cout << "Dia: "; cin >> d;
			cout << "Mes: "; cin >> m;
			cout << "Año: "; cin >> y;
			Fecha f1(d, m, y);
			Internacional::Fecha f2(d, m, y);
			cout << "Fecha con formato europeo: "; f1.prt();
			cout << "Fecha con formato internacional: "; f2.prt();
			system("pause");
		}
		if (opc == 2) {
			cout << "\nNombres leidos de fichero: " << endl;
			ifstream f("Nombres.txt");
			if (!f) cerr << "No se abre Nombres.txt" << endl;
			else {
				names = LeerDeFichero(f); f.close();
				mostrarNombres(names); flag2 = 1;
			}
			system("pause");
		}
		if (opc == 3 && flag2 == 1) {
			cout << "\nNombres ordenados alfabeticamente: " << endl;
			sort(names.begin(), names.end());
			mostrarNombres(names);
			system("pause");
		}
		if (opc == 4 && flag2 == 1) {
			cout << "\nAñadir central: " << endl;
			opc2 = Menu2();
			mostrarNombres(names);
			cout << "Numero"; cin >> k;
			cout << "\nCoste(Euros)"; cin >> c;
			if (opc2 == 1) { //Eolica
				int off;
				cout << "Offshore: 1.Si 2.No"; cin >> off;
				Eolica* e; //puntero apuntando a memoria que llamamos e
				if (off == 1) {
					e = new EolicaOffshore(names[k], c); //llenamos a el espacio en la memoria "e" de esa informacion
				} 
				else e = new Eolica(names[k], c);
				do {
					cout << "Pot turbina"; cin >> p;
					e->AddTurbina(p);
					cout << "Otra?"; cin >> otra;
				} while (otra == 1);
			}
			system("pause");
		}
		if (opc == 5) {
			cout << "Añadir mantenimiento" << endl;
			// Añadir código necesario
			system("pause");
		}
		if (opc == 6) {
			cout << "\nMostrar informacion de centrales" << endl;
			// Añadir código necesario
			system("pause");
		}
		if (opc == 8) {
			cout << "\nAjustar potencia de una Central" << endl;
			// Añadir código necesario
			system("pause");
		}
		if (opc == 9) {
			cout << "\nAjustar potencia del sistema" << endl;
			// Añadir código necesario
			system("pause");
		}
		if (opc == 10) {
			cout << "\nSalir" << endl;
			// Añadir código necesario
		}
	}
}