#include<bits/stdc++.h>
using namespace std;
int System(const char* s){return cout<<s<<"\n",0;}
int main(){
    const string name="perm";
    string s=name,id,path="~/HN-0114/"+s+"/";
    cin>>id;
    system("g++ data.cpp -o data");
    system("./data > perm3.in");
    system(("g++ "+path+"grader.cpp "+path+s+".cpp -o "+path+s+" -std=gnu++14 -O2 -static -Wall -Wextra -Wshadow -Wconversion -D ndkjgbikdgbvnidrngbvdrjngb").c_str());
    system((path+s+" < "+path+s+id+".in > "+path+s+".out").c_str());
    freopen((s+".out").c_str(),"r",stdin);
    ifstream inf(s+id+".in");
    cin>>s;
    if(s!="Correct.")return cout<<"0 pts.\n",0;
    int C,m;
    cin>>m,inf>>C;
    if(C>=1&&C<=3){
        if(m<=100)cout<<"5 pts.\n";
        else cout<<"0 pts.\n";
        return 0;
    }
    else if(C>=4&&C<=8){
        if(m<=100)cout<<"5 pts.\n";
        else if(m<=200)printf("%.2f pts\n",5*(1-sqrt(m-100)/50));
        else if(m<=4950)printf("%.2f pts\n",5*(0.8-sqrt(m-200)/170));
        else cout<<"0 pts.\n";
        return 0;
    }
    if(m<=30000)cout<<"5 pts.\n";
    else if(m<=30015)printf("%.2f pts\n",5*(1-(7.0*(m-30000))/(5*(5*m-149991))));
    else if(m<=60000)printf("%.2f pts\n",5*(0.75-sqrt(m-30015)/700));
    else printf("%.2f pts\n",5*(0.5-sqrt(m-60000)/2500));
    return 0;
}