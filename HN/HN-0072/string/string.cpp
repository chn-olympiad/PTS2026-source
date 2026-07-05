// string
#include<bits/stdc++.h>
using namespace std;
int c,t;
int n,k;
string s;
void work(){
    cin>>n>>k>>s;
    if(4<=c&&c<=6){
        int lim=0;
        for(int i=1;i<n;i++)lim+=(i+1)*(n-i);
        if(k<lim){cout<<"Impossible\n";return;}
        {
            k-=lim;
            int i=n-1;
            while(k){
                if(k>=i*(i+1)/2){
                    k-=i*(i+1)/2;
                    s.push_back('0');
                    i=max(i+1,n-1);
                }
                else{
                    s.push_back('1');
                    i=1;
                }
            }
            cout<<s<<"\n";
            return;
        }
        cout<<"Impossible\n";
        return ;
    }
    if(7<=c&&c<=9){
        int lim=0;
        for(int i=1;i<n;i++)lim+=(i+1)*(n-i);
        if(k<lim){cout<<"Impossible\n";return;}
        if(k==lim){cout<<s<<"\n";return;}
        cout<<"Impossible\n";
        return ;
    }
    cout<<"Impossible\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--)work();
    return 0;
}