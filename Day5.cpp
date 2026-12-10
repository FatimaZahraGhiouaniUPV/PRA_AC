#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_set>
using namespace std;

class GrafoMicro{
    private:
        vector<string> operaciones;
    
        long long aplicar_boton(long long valor, string boton){
            if (!con_corchetes(boton)) return valor;

            if (con_corchetes(boton)){
                boton=quitar_corchetes(boton);
                if (!boton.compare("oct")){
                    ostringstream oss;
                    oss << oct << valor;
                    valor=stoll(oss.str(), nullptr, 10);
                }
                else if (!boton.compare("bksp")){
                    valor/=10;
                }
                else if(boton.find("->")!=string::npos){
                    auto pos= boton.find("->");
                    string a = boton.substr(0, pos);
                    string b = boton.substr(pos+2);
                    valor=aplicar_reemplazo(valor, a, b);

                }
                else if (boton[0]=='*'){
                    string val=boton.substr(1);
                    valor=stoll(val)*valor;
                }
                else if(boton[0]=='/'){
                    string val=boton.substr(1);
                    valor=valor/stoll(val);
                }
                else{
                    if (valor==0) valor=stoll(boton);
                    else{
                        string oldValor=to_string(valor);
                        oldValor.append(boton);
                        valor=stoll(oldValor);
                    }
                }
            }
            return valor;

        }

        bool con_corchetes(const string& boton){
                return boton.size() >=2 && boton.front() == '[' && boton.back()==']';

        }
        string quitar_corchetes(string& boton){
            return boton.substr(1, boton.size()-2);
        }

        long long aplicar_reemplazo(long long valor, const string& a, const string& b){
            string texto=to_string(valor);
            string res;
            size_t inicio =0;
            size_t pos = texto.find(a, inicio);

            while (pos!= string::npos){
                res.append(texto, inicio, pos-inicio);
                res+=b;
                inicio=pos+a.size();
                pos=texto.find(a, inicio);
            }
            res.append(texto, inicio);
            return stoll(res);
        }
        public:
            GrafoMicro(const vector<string>& lista_botones) : operaciones(lista_botones) {}

            vector<long long> vecinos(long long valor){
                vector<long long> siguientes;
                for (const string& b :operaciones){
                    siguientes.push_back(aplicar_boton(valor, b));
                }
                return siguientes;
            }

};

int main(){
    vector<string> botones;
    string token;
    while (cin>>token){
        botones.push_back(token);
    }
    GrafoMicro grafo(botones);

    unordered_set<long long> alcanzables;
    vector<long long> nivActual={0}; //Exploración por niveles
    alcanzables.insert(0);

    for (int i=1; i<=3; i++){
        vector<long long> siguienteNivel;
        for (long long num:nivActual){
            for (long long sig: grafo.vecinos(num)){
                if (alcanzables.insert(sig).second){
                    siguienteNivel.push_back(sig);
                }

            }
        }
        nivActual=siguienteNivel;

    }

    long long suma=0;
    for (long long x:alcanzables){
        suma+=x;
    }
    cout<<suma<<endl;

    return 0;
}