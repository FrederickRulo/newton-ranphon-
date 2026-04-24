#include <iostream>
#include <cmath>
using namespace std;

struct Terme {
    int type;
    double coeff;
};

Terme termes[20];
int n;

// f(x)
double f(double x){
    double res = 0;
    for(int i=0; i<n; i++){
        switch(termes[i].type){
            case 0: res += termes[i].coeff; break;
            case 1: res += termes[i].coeff * pow(x,3); break;
            case 2: res += termes[i].coeff * pow(x,2); break;
            case 3: res += termes[i].coeff * x; break;
            case 4: res += termes[i].coeff * sin(x); break;
            case 5: res += termes[i].coeff * cos(x); break;
            case 6: res += termes[i].coeff * tan(x); break;
        }
    }
    return res;
}

// f'(x)
double df(double x){
    double res = 0;
    for(int i=0; i<n; i++){
        switch(termes[i].type){
            case 0: res += 0; break;
            case 1: res += termes[i].coeff * 3*x*x; break;
            case 2: res += termes[i].coeff * 2*x; break;
            case 3: res += termes[i].coeff; break;
            case 4: res += termes[i].coeff * cos(x); break;
            case 5: res += termes[i].coeff * (-sin(x)); break;
            case 6: res += termes[i].coeff * (1/(cos(x)*cos(x))); break;
        }
    }
    return res;
}


void afficherFonction(){
    cout << "\nFonction entrée : f(x) = ";

    for(int i=0; i<n; i++){
        if(i != 0 && termes[i].coeff >= 0)
            cout << " + ";

        switch(termes[i].type){
            case 0: cout << termes[i].coeff; break;
            case 1: cout << termes[i].coeff << "x³"; break;
            case 2: cout << termes[i].coeff << "x²"; break;
            case 3: cout << termes[i].coeff << "x"; break;
            case 4: cout << termes[i].coeff << "sin(x)"; break;
            case 5: cout << termes[i].coeff << "cos(x)"; break;
            case 6: cout << termes[i].coeff << "tan(x)"; break;
        }
    }

    cout << endl;
}

int main(){

    cout << "Nombre de termes: ";
    cin >> n;

    cout << "\nTypes disponibles:\n";
    cout << "0: constante\n1: x³\n2: x²\n3: x\n4: sin(x)\n5: cos(x)\n6: tan(x)\n";

    for(int i=0; i<n; i++){
        cout << "\nTerme " << i+1 << endl;

        cout << "Type: ";
        cin >> termes[i].type;

        cout << "Coefficient: ";
        cin >> termes[i].coeff;
    }

    
    afficherFonction();

    
    double x = 1;
    double epsilon = 0.00001;

    int iter = 0;

    
    while (fabs(f(x)) > epsilon && iter < 100){

        if(df(x) == 0){
            cout << "Erreur: dérivée nulle !" << endl;
            return 0;
        }

        x = x - f(x)/df(x);
        iter++;
    }
    cout << "______________________________"<<endl;

    cout << "\nSolution ≈ " << x << endl;

    cout << "______________________________"<<endl;


    return 0;
}