#include<bits/stdc++.h>
using namespace std;

int c;

void quitfwa(const string &msg){
    cerr<<msg<<" (testcase "<<c<<")"<<endl;
    exit(1);
}

int main(){
    ifstream fin("string.in"),fout("string.out"),fans("string.ans");
    int T;
    fin>>T;
    fin>>T;
    for(c=1;c<=T;c++){
        int n,k;
        fin>>n>>k;
        string s;
        fin>>s;
        string pans,jans;
        fout>>pans;
        fans>>jans;
        bool ppossible=pans!="Impossible";
        bool jpossible=jans!="Impossible";
        if(ppossible!=jpossible){
            quitfwa("wrong answer");
        }
        if(!jpossible){
            continue;
        }
        if(pans.size()!=jans.size()){
            quitfwa("not best answer");
        }
        for(size_t i=0;i<pans.size();i++){
            if(pans[i]!='0'&&pans[i]!='1'){
                quitfwa("invalid answer");
            }
        }
        int ans=0;
        for(size_t i=0;i<pans.size();i++){
            string tt;
            for(size_t j=i;j<pans.size();j++){
                tt+=pans[j];
                ans+=tt<s;
            }
        }
        if(ans!=k){
            quitfwa("found "+to_string(ans)+", expected "+to_string(k));
        }
    }
    cerr<<"Correct"<<endl;
}