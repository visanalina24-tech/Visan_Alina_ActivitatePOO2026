#include<iostream>
#include<string>
#include <fstream>

using namespace std;

class ExceptiePersonalizata : public exception
{
public:
	ExceptiePersonalizata(const char* mesaj) :exception(mesaj) {}
};

class Editura {
private:
	string denumire;
	string oras;

public:
	Editura(string denumire = "N/A", string oras = "Bucuresti") : denumire(denumire), oras(oras) {}

	string getDenumire() const
	{
		return this->denumire;
	}

	string getOras() const
	{
		return this->oras;
	}

	void setDenumire(string denumire)
	{
		this->denumire = denumire;
	}

	void setOras(string oras)
	{
		this->oras = oras;
	}
};

class Carte {
protected:
	const int cod;
	string titlu;
	float cost;
public:
	static const float COST_MINIM;
	Carte() :cod(0), titlu("Ion"), cost(5000) {}

	Carte(int codC, string titluC, float costC) :cod(codC), titlu(titluC), cost(costC) {
		if (cost < COST_MINIM) {
			throw ExceptiePersonalizata("Costul este prea mic!");
		}
	}

	virtual void afisare() {
		cout << endl << "Cod: " << this->cod;
		cout << endl << "Titlu: " << this->titlu;
		cout << endl << "Cost: " << this->cost;
	}

	~Carte() {}

	virtual float getProcentDiscount() = 0;
};

const float Carte::COST_MINIM = 1;

class CarteRedusa : public Carte {
private:
	float procentDiscount;
	Editura editura;

public:
	CarteRedusa() : Carte(), procentDiscount(10), editura() {}

	CarteRedusa(int cod, string titlu, float cost, float procentDiscount, string denumireEditura, string orasEditura)
		: Carte(cod, titlu, cost), procentDiscount(procentDiscount), editura(denumireEditura, orasEditura) {
	}

	void afisare() override {
		this->Carte::afisare();
		cout << endl << "Procent discount: " << this->procentDiscount;
		cout << endl << "Denumire editura: " << this->editura.getDenumire();
		cout << endl << "Oras editura: " << this->editura.getOras();
	}

	float getProcentDiscount() {
		return this->procentDiscount;
	}

	CarteRedusa& operator=(const CarteRedusa& alta)
	{
		if (this != &alta)
		{
			this->titlu = alta.titlu;
			this->cost = alta.cost;
			this->procentDiscount = alta.procentDiscount;
			this->editura.setDenumire(alta.editura.getDenumire());
			this->editura.setOras(alta.editura.getOras());
		}
		return *this;
	}

	friend ofstream& operator<<(ofstream& fout, const CarteRedusa& cr)
	{
		fout << cr.cod << " " << cr.titlu << " " << cr.cost
			<< " " << cr.procentDiscount << " " << cr.editura.getDenumire()
			<< " " << cr.editura.getOras() << endl;

		return fout;
	}

	friend ifstream& operator>>(ifstream& fin, CarteRedusa& cr)
	{
		int cod;
		string titlu;
		float cost;
		float procentDiscount;
		string denumireEditura;
		string orasEditura;

		if (fin >> cod >> titlu >> cost >> procentDiscount >> denumireEditura >> orasEditura)
		{
			CarteRedusa copieCarteRedusa(cod, titlu, cost, procentDiscount, denumireEditura, orasEditura);
			cr = copieCarteRedusa;
		}
		return fin;
	}
};

template<typename T, typename Q>
class InterfataCalcul {
public:
	virtual T adunare(T a, Q b) = 0;
	virtual T scadere(T a, T b) = 0;
	virtual T inmultire(T a, T b) = 0;
	virtual T impartire(T a, T b) = 0;
};

template<typename T, typename Q>
class OperatieCalcul : public InterfataCalcul<T, Q> {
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
		throw ExceptiePersonalizata("Nu putem avea impartire la 0!");
	}
};

int main() {
	CarteRedusa c1(1, "Ion", 2, 10, "Polirom", "Iasi");
	CarteRedusa c2(2, "Enigma_Otiliei", 15, 8, "Humanitas", "Bucuresti");
	CarteRedusa c3(3, "Morometii", 10, 12, "Litera", "Cluj");

	ofstream fout("carti.txt");
	if (!fout.is_open())
	{
		throw ExceptiePersonalizata("Nu s-a putut deschide fisierul pentru scriere.");
	}
	fout << c1 << c2 << c3;
	fout.close();

	ifstream fin("carti.txt");
	if (!fin.is_open()) {
		throw ExceptiePersonalizata("Nu s-a putut deschide fisierul pentru citire.");
	}

	CarteRedusa carteCitita;
	cout << endl << endl << "Citite din fisier:";
	while (fin >> carteCitita) {
		carteCitita.afisare();
		cout << endl;
	}
	fin.close();

	InterfataCalcul<int, int>* calculInt = new OperatieCalcul<int, int>();
	cout << endl << calculInt->adunare(1, 2);
	delete calculInt;

	InterfataCalcul<double, double>* calculDouble = new OperatieCalcul<double, double>();
	cout << endl << calculDouble->inmultire(1.50, 4.50);
	delete calculDouble;

	InterfataCalcul<double, int>* calculDoubleInt = new OperatieCalcul<double, int>();
	cout << endl << calculDoubleInt->adunare(1.52, 2);
	delete calculDoubleInt;

	return 0;
}