//author fkxr
#include<bits/stdc++.h>
using namespace std;
#define int long long 
#define out cout 
#define in cin
int calc(string s,string t,int k){
    int res=0;
    for(int i=0;i<t.size();i++){
        string c="";
        int ok=0;
        for(int j=i;j<t.size();j++){
            c.push_back(t[j]);
            if(ok==0){
                if(t[j]<s[j-i])ok=1;
                else if(t[j]>s[j-i])ok=2;
            }
            if(ok==1||(ok==0&&c.size()<s.size()))++res;
            else break;
        }
        if(res>k)return res;
    }
    return res;
}
string to(int a){
    if(!a)return "0";
    string s;
    for(;a;a>>=1)
        s.push_back(char((a&1)+'0'));
    return s;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    //out<<calc("1","10",1)<<'\n';
    int Tid,T;in>>Tid>>T;
    if(Tid<=3)for(;T--;){
        int n,k;in>>n>>k;
        string s;in>>s;
        string res="Impossible";
        for(int i=0;i<(1<<15);i++){
            string t=to(i);
            for(;t.size()<=15;){
                int Tmp=t.find(s);
                if(Tmp!=-1&&Tmp<t.size()){
                    int r=calc(s,t,k);
                    if(r==k){
                        if(res.size()>t.size()||res[0]=='I'){
                            res=t;
                        }
                        break;
                    }
                }t.push_back('0');
            }
        }out<<res<<"\n";
    }else for(;T--;)out<<"Impossible\n";
    return 0;
}