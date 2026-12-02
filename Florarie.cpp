//#include<iostream>
//#include<string>
//
//using namespace std;
//
//enum Amplasare { CENTRU = 1, MARGINE = 2 };
//
//class Florarie {
//private:
//	const int cod;
//	Amplasare amplasare;
//	string nume;
//	float incasariTotale;
//	int nrBuchete;
//	float* costuri;
//public:
//	static int nrFlorarii;
//	Florarie() :cod(++nrFlorarii) {
//		//this->cod = 0;
//		this->nume = "Florarie generala";
//		this->incasariTotale = 0;
//		this->amplasare = MARGINE;
//		this->nrBuchete = 0;
//		this->costuri = nullptr;
//	}
//
//	Florarie(int cod, string nume, float incasariTotale, int nrBuchete, float* costuri, Amplasare amplasare) :cod(cod) {
//		//this->cod = 0;
//		nrFlorarii++;
//		this->nume = nume;
//		this->incasariTotale = incasariTotale;
//		this->amplasare = amplasare;
//		this->nrBuchete = nrBuchete;
//		this->costuri = new float[nrBuchete];
//		for (int i = 0; i < this->nrBuchete; i++)
//		{
//			this->costuri[i] = costuri[i];
//		}
//		delete[] costuri;
//	}
//
//	Florarie(const Florarie& copie) :cod(++nrFlorarii) {
//		this->nume = copie.nume;
//		this->nrBuchete = copie.nrBuchete;
//		this->incasariTotale = copie.incasariTotale;
//		this->amplasare = copie.amplasare;
//
//		if (copie.costuri != nullptr) {
//			this->costuri = new float[this->nrBuchete];
//			for (int i = 0; i < this->nrBuchete; i++)
//			{
//				this->costuri[i] = copie.costuri[i];
//			}
//		}
//		else {
//			this->costuri = nullptr;
//		}
//
//	}
//
//	void operator=(const Florarie& copie) {
//		this->nume = copie.nume;
//		this->nrBuchete = copie.nrBuchete;
//		this->incasariTotale = copie.incasariTotale;
//		this->amplasare = copie.amplasare;
//
//		if (this->costuri != nullptr) {
//			delete[] this->costuri;
//			this->costuri = nullptr;
//		}
//
//		if (copie.costuri != nullptr) {
//			this->costuri = new float[this->nrBuchete];
//			for (int i = 0; i < this->nrBuchete; i++)
//			{
//				this->costuri[i] = copie.costuri[i];
//			}
//		}
//		else {
//			this->costuri = nullptr;
//		}
//
//	}
//
//	//get si set pentru nrBuchete
//	int getNrBuchete() {
//		return this->nrBuchete;
//	}
//
//	void setNrBuchete(int valoareNoua) {
//		if (valoareNoua >= 0) {
//			this->nrBuchete = valoareNoua;
//		}
//		else {
//			throw exception();
//			//throw 404;
//			//throw "Valoare negativa!";
//		}
//	}
//
//	//get si set pentru costuri
//	float* getCosturi() {
//		//return this->costuri;
//		float* vCosturi = new float[this->nrBuchete];
//		for (int i = 0; i < this->nrBuchete; i++)
//		{
//			vCosturi[i] = this->costuri[i];
//		}
//		return vCosturi;
//	}
//
//	void setCosturi(float* vCosturi, int dim) {
//		setNrBuchete(dim);
//
//		if (this->costuri != nullptr) {
//			delete[] this->costuri;
//			this->costuri = nullptr;
//		}
//
//		if (vCosturi != nullptr) {
//			this->costuri = new float[this->nrBuchete];
//			for (int i = 0; i < this->nrBuchete; i++)
//			{
//				this->costuri[i] = vCosturi[i];
//			}
//
//			delete[] vCosturi;
//		}
//		else {
//			this->costuri = nullptr;
//		}
//	}
//
//	void afisare() {
//		cout << endl << "Cod: " << this->cod;
//		cout << endl << "Nume: " << this->nume;
//		cout << endl << "Incasari totale: " << this->incasariTotale;
//		cout << endl << "Amplasare: ";
//		if (this->amplasare == 1) {
//			cout << "CENTRU";
//		}
//		else {
//			cout << "MARGINE";
//
//		}
//		cout << endl << "Nr. buchete: " << this->nrBuchete;
//		if (this->nrBuchete > 0) {
//			cout << " cu urmatoarele costuri: ";
//			for (int i = 0; i < this->nrBuchete - 1; i++)
//			{
//				cout << this->costuri[i] << " lei, ";
//			}
//			cout << this->costuri[this->nrBuchete - 1] << " lei.";
//		}
//	}
//
//	bool operator<(const Florarie& f) {
//		return this->nrBuchete < f.nrBuchete;
//	}
//
//	~Florarie() {
//		cout << endl << "S-a apelat destructorul!";
//		if (this->costuri != nullptr) {
//			delete[] this->costuri;
//		}
//	}
//
//	void operator+=(float incasariTotaleDeAdunat) {
//		this->incasariTotale += incasariTotaleDeAdunat;
//	}
//
//	//operatorul negatie
//	bool operator!() {
//		return this->incasariTotale > 0;
//	}
//
//	//operatorul functie
//	float operator()(float valoareDeAdaugat)
//	{
//		return this->incasariTotale + valoareDeAdaugat;
//	}
//
//	//operatorul index
//	float& operator[](int index) {
//		if (index >= 0 && index < this->nrBuchete) {
//			return this->costuri[index];
//		}
//		else {
//			throw exception();
//		}
//	}
//
//	//operator << / operator de afisare
//	friend void operator<<(ostream& out, Florarie f) {
//		out << endl << "Operator de afisare: ";
//		out << endl << "Cod: " << f.cod;
//		out << endl << "Nume: " << f.nume;
//		out << endl << "Incasari totale: " << f.incasariTotale;
//		out << endl << "Amplasare: ";
//		if (f.amplasare == CENTRU) out << "CENTRU";
//		if (f.amplasare == MARGINE) out << "MARGINE";
//		out << endl << "Nr buchete: " << f.nrBuchete;
//		if (f.costuri != nullptr) {
//			out << endl << "Costuri: ";
//			for (int i = 0; i < f.nrBuchete - 1; i++) {
//				out << f.costuri[i] << " lei, ";
//			}
//			out << f.costuri[f.nrBuchete - 1] << " lei.";
//		}
//	}
//
//	friend void operator>>(istream& in, Florarie& f);
//
//	//postincrementare ob++
//	Florarie operator++(int) {
//		Florarie copie = *this;
//		this->incasariTotale++;
//
//		return copie;
//	}
//
//	//preincrementare ++ob
//	Florarie operator++() {
//		this->incasariTotale++;
//		return *this;
//	}
//
//	//cast explicit
//	explicit operator int() {
//		return this->nrBuchete;
//	}
//};
//
//void operator>>(istream& in, Florarie& f) {
//	cout << endl << "Incasari totale: ";
//	in >> f.incasariTotale;
//
//	cout << endl << "Nume: ";
//	in >> f.nume;
//
//	cout << endl << "Amplasare: ";
//	int amplasare;
//	in >> amplasare;
//
//	if (amplasare == 1) f.amplasare = CENTRU;
//	if (amplasare == 2) f.amplasare = MARGINE;
//
//	cout << endl << "Nr buchete: ";
//	in >> f.nrBuchete;
//
//	cout << endl << "Costuri: ";
//
//	if (f.costuri != nullptr) {
//		delete[] f.costuri;
//		f.costuri = nullptr;
//	}
//
//	f.costuri = new float[f.nrBuchete];
//	for (int i = 0; i < f.nrBuchete; i++) {
//		cout << endl << "costuri[" << i << "]: ";
//		in >> f.costuri[i];
//	}
//}
//
//int Florarie::nrFlorarii = 0;
//
//void main() {
//	Florarie florarieGenerala;
//
//	if (!florarieGenerala) {
//		cout << endl << "Incasarile totale sunt pozitive!";
//	}
//	else {
//		cout << endl << "Nu exista incasari!";
//	}
//
//	cout << endl << florarieGenerala(100);
//
//	cout << florarieGenerala;
//
//	float* costuri = new float[3] {18.5, 24, 15.5};
//	Florarie* florarieTrandafir = new Florarie(7, "FlorarieTrandafir", 97000, 3, costuri, CENTRU);
//	(*florarieTrandafir) += 100;
//
//	if (florarieGenerala < *florarieTrandafir) {
//		cout << endl << "Floraria Generala are mai putine buchete decat floraria Trandafir!";
//	}
//	else {
//		cout << endl << "Floraria Trandafir are mai putine buchete decat floraria Generala!";
//	}
//
//	(*florarieTrandafir)[0] = 20;
//
//	cout << endl << (*florarieTrandafir)[0];
//
//	cout << *florarieTrandafir;
//
//	//Florarie florarieUnirii;
//	//cin >> florarieUnirii;
//	//cout << florarieUnirii;
//
//	Florarie florarie1 = florarieGenerala++;
//
//	cout << florarie1;
//	cout << florarieGenerala;
//
//	Florarie florarie2 = ++florarieGenerala;
//
//	cout << florarie2;
//	cout << florarieGenerala;
//
//	cout << endl << "Cast florarie -> int: " << int(*florarieTrandafir);
//
//	delete florarieTrandafir;
//
//	cout << endl << "Numar florarii: " << Florarie::nrFlorarii;
//}