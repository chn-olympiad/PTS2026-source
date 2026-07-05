#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,k;
bool flag=0;
string s;
void dfs(string t,int len){
    if(flag)return;
    if(t.size()==len){
        bool res=0;
        for(int i=0;i+n-1<t.size();i++){
            if(t.substr(i,n)==s){
                res=1;
                break;
            }
        }
        if(res){
            int cnt=0;
            for(int l=0;l<t.size();l++){
                for(int r=l;r<t.size();r++){
                    string tmp=t.substr(l,r-l+1);
                    if(tmp<s)cnt++;
                }
            }
            if(cnt!=k)res=0;
        }
        if(res){
            cout<<t<<endl;
            flag=1;
        }
        return;
    }
    dfs(t+'0',len);
    dfs(t+'1',len);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    cin>>c>>T;
    while(T--){
        flag=0;
        cin>>n>>k>>s;
        for(int i=n;i<=15;i++){
            dfs("",i);
            if(flag)break;
        }
        if(!flag)cout<<"Impossible"<<endl;
    }

    return 0;
}