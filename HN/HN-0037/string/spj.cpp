#include<bits/stdc++.h>
using namespace std;
const int maxq = 100;
string S[maxq];
int n[maxq],k[maxq];
string ans[maxq],output[maxq];
int c,t;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    cin>>c>>t;
    for(int i=1;i<=t;i++){
        cin>>n[i]>>k[i]>>S[i];
    }
    freopen("string.ans","r",stdin);
    for(int i=1;i<=t;i++){
        cin>>ans[i];
    }
    freopen("string.out","r",stdin);
    for(int i=1;i<=t;i++){
        cin>>output[i];
    }
    for(int i=1;i<=t;i++){
        if((ans[i]=="Impossible")!=(output[i]=="Impossible")){
            cout<<"WA\n";
            return 0;
        }
        if(ans[i]=="Impossible") continue;
        if(ans[i].size()!=output[i].size()){
            cout<<"WA\n";
        }
        int cnt=0;
        bool flag=false;
        for(int j=0;j<output[i].size();j++){
            for(int k=j;k<output[i].size();k++){
                string s;
                for(int z=j;z<=k;z++) s+=output[i][z];
                if(s<S[i]) cnt++;
                if(s==S[i]) flag=true;
            }
        }
        if(cnt!=k[i]||flag==false){
            cout<<"WA\n";
        }
    }
    cout<<"AC\n";
    return 0;
}