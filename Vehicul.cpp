#include<iostream>
#include<string>
#include <fstream>

using namespace std;

class ExceptieAplicatie : public exception
{
public:
	ExceptieAplicatie(const char* mesaj) :exception(mesaj) {}
};

class Brand {
private:
	string marca;
	string sediu;

public:
	Brand(string marca = "N/A", string sediu = "Romania") : marca(marca), sediu(sediu) {}

	string getMarca() const
	{
		return this->marca;
	}

	string getSediu() const
	{
		return this->sediu;
	}

	void setMarca(string marca)
	{
		this->marca = marca;
	}

	void setSediu(string sediu)
	{
		this->sediu = sediu;
	}
};

class Vehicul {
protected:
	const int serie;
	string model;
	float valoare;
public:
	static const float VALOARE_MINIMA;
	Vehicul() :serie(0), model("Duster"), valoare(5000) {}

	Vehicul(int serieV, string modelV, float valoareV) :serie(serieV), model(modelV), valoare(valoareV) {
		if (valoare < VALOARE_MINIMA) {
			throw ExceptieAplicatie("Valoarea este prea mica!");
		}
	}

	virtual void afisare() {
		cout << endl << "Serie: " << this->serie;
		cout << endl << "Model: " << this->model;
		cout << endl << "Valoare: " << this->valoare;
	}

	~Vehicul() {}

	virtual float getProcentPromotie() = 0;
};

const float Vehicul::VALOARE_MINIMA = 1;

class VehiculPromotional : public Vehicul {
private:
	float procentPromotie;
	Brand brand;

public:
	VehiculPromotional() : Vehicul(), procentPromotie(10), brand() {}

	VehiculPromotional(int serie, string model, float valoare, float procentPromotie, string marcaBrand, string sediuBrand)
		: Vehicul(serie, model, valoare), procentPromotie(procentPromotie), brand(marcaBrand, sediuBrand) {
	}

	void afisare() override {
		this->Vehicul::afisare();
		cout << endl << "Procent promotie: " << this->procentPromotie;
		cout << endl << "Marca: " << this->brand.getMarca();
		cout << endl << "Sediu: " << this->brand.getSediu();
	}

	float getProcentPromotie() {
		return this->procentPromotie;
	}

	VehiculPromotional& operator=(const VehiculPromotional& altul)
	{
		if (this != &altul)
		{
			this->model = altul.model;
			this->valoare = altul.valoare;
			this->procentPromotie = altul.procentPromotie;
			this->brand.setMarca(altul.brand.getMarca());
			this->brand.setSediu(altul.brand.getSediu());
		}
		return *this;
	}

	friend ofstream& operator<<(ofstream& fout, const VehiculPromotional& vp)
	{
		fout << vp.serie << " " << vp.model << " " << vp.valoare
			<< " " << vp.procentPromotie << " " << vp.brand.getMarca()
			<< " " << vp.brand.getSediu() << endl;

		return fout;
	}

	friend ifstream& operator>>(ifstream& fin, VehiculPromotional& vp)
	{
		int serie;
		string model;
		float valoare;
		float procentPromotie;
		string marcaBrand;
		string sediuBrand;

		if (fin >> serie >> model >> valoare >> procentPromotie >> marcaBrand >> sediuBrand)
		{
			VehiculPromotional copieVehiculPromotional(serie, model, valoare, procentPromotie, marcaBrand, sediuBrand);
			vp = copieVehiculPromotional;
		}
		return fin;
	}
};

template<typename T, typename Q>
class InterfataAritmetica {
public:
	virtual T adunare(T a, Q b) = 0;
	virtual T scadere(T a, T b) = 0;
	virtual T inmultire(T a, T b) = 0;
	virtual T impartire(T a, T b) = 0;
};

template<typename T, typename Q>
class CalculatorAritmetic : public InterfataAritmetica<T, Q> {
public:
	T adunare(T a, Q b) {
		return a + b;
	}

	T scadere(T a, T b) {
		return a - b;
	}

	T inmultire(T a, T b) {
		return a * b;
	}

	T impartire(T a, T b) {
		if (b != 0) {
			return a / b;
		}
		throw ExceptieAplicatie("Nu putem avea impartire la 0!");
	}
};

int main() {
	VehiculPromotional v1(1, "Logan", 2, 10, "Dacia", "Mioveni");
	VehiculPromotional v2(2, "Octavia", 15, 8, "Skoda", "Mlada_Boleslav");
	VehiculPromotional v3(3, "Golf", 10, 12, "Volkswagen", "Wolfsburg");

	ofstream fout("vehicule.txt");
	if (!fout.is_open())
	{
		throw ExceptieAplicatie("Nu s-a putut deschide fisierul pentru scriere.");
	}
	fout << v1 << v2 << v3;
	fout.close();

	ifstream fin("vehicule.txt");
	if (!fin.is_open()) {
		throw ExceptieAplicatie("Nu s-a putut deschide fisierul pentru citire.");
	}

	VehiculPromotional vehiculCitit;
	cout << endl << endl << "Citite din fisier:";
	while (fin >> vehiculCitit) {
		vehiculCitit.afisare();
		cout << endl;
	}
	fin.close();

	InterfataAritmetica<int, int>* aritmeticaInt = new CalculatorAritmetic<int, int>();
	cout << endl << aritmeticaInt->adunare(1, 2);
	delete aritmeticaInt;

	InterfataAritmetica<double, double>* aritmeticaDouble = new CalculatorAritmetic<double, double>();
	cout << endl << aritmeticaDouble->inmultire(1.50, 4.50);
	delete aritmeticaDouble;

	InterfataAritmetica<double, int>* aritmeticaDoubleInt = new CalculatorAritmetic<double, int>();
	cout << endl << aritmeticaDoubleInt->adunare(1.52, 2);
	delete aritmeticaDoubleInt;

	return 0;
}