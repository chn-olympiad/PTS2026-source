#include<bits/stdc++.h>
using namespace std;
int c,T,n,k;
char s[205];
int main(){
    freopen("string.in","r",stdin);
    froepen("string.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>c>>T;
    while(T--){
        cin>>n>>k>>(s+1);
        if(c==0||c>=4&&c<=6){
            if(n==1) cout<<"Impossible\n";
            else{
                int v1=k*2+(n-1)*(n-2), v2=(n-1)*2;
                if(v1%v2==0){
                    int len=v1/v2;
                    for(int i=1;i<=len;i++)
                        cout<<"0";
                    cout<<"\n";
                }
                else cout<<"Impossible\n";
            }
        }
    }
    return 0;
}