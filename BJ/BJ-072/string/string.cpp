#include<iostream>
#include<cstring>
using namespace std;
const int MAXN=2e2+10;
string t;
int n,k;
int Cnt(string s){
    int sz=s.size(),ret=0;
    for(int i=0;i<sz;i++){
        string tmp;
        bool eq=1;
        for(int j=i;j<sz;j++){
            tmp.push_back(s[j]);
            if(j-i+1>t.size()){
                if(eq){
                    break;
                }
                else{
                    // cout<<i<<" "<<j<<endl;
                    ret++;
                }
            }
            else{
                if(!eq||s[j]<t[j-i]){
                    // cout<<i<<" "<<j<<endl;
                    ret++;
                    eq=0;
                }
                else if(s[j]==t[j-i]&&(j-i+1)<t.size()){
                    // cout<<i<<" "<<j<<endl;
                    ret++;
                }
                else{
                    break;
                }
            }
            /*
            if(tmp<s){
                ret++;
            }
            else{
                break;
            }*/
        }
    }
    return ret;
}
string ans="";
void Dfs(string s){
    if(ans!=""&&s.size()>=ans.size()){
        return;
    }
    if(s.size()>15){
        return;
    }
    int cnt=Cnt(s);
    if(cnt>k){
        return;
    }
    else if(cnt==k){
        ans=s;
        return;
    }
    Dfs("0"+s);
    Dfs("1"+s);
    Dfs(s+"0");
    Dfs(s+"1");
}
void Work(){
    cin>>n>>k>>t;
    if(t=="0"&&k){
        cout<<"Impossible"<<endl;
        return;
    }
    // cout<<"Cnt 0101:"<<Cnt("0101")<<endl;
    ans="";
    Dfs(t);
    if(ans!=""){
        cout<<ans<<endl;
    }
    else{
        cout<<"Impossible"<<endl;
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--){
        Work();
    }
    return 0;
}