#include <bits/stdc++.h>
using namespace std;
int c,t,n,k,sum,val[3005],now,cnt;
bool fin;
string s,T;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    std::ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        if(c>=4 and c<=6){
            sum=0;
            for(int i=1;i<n;i++){
                val[i]=val[i-1]+i;
                sum+=val[i];
            }
            if(sum>k){
                cout<<"Impossible"<<endl;
                continue;
            }
            k-=sum;
            for(int i=1;i<=k/val[n-1];i++)
                cout<<0;
            k%=val[n-1];
            for(int i=n-1;i>=1;i--){
                while(k>val[i]){
                    cout<<1;
                    for(int j=1;j<=i;j++)
                        cout<<0;
                    k-=val[i];
                }
            }
            cout<<endl;
            continue;
        }
        fin=0;
        for(int it=1;it<=15;it++){
            for(int S=0;S<(1<<it);S++){
                int j=0;
                sum=0;
                T="";
                for(int i=0;i<it;i++){
                    if((S>>i)&1)
                        T=T+"1";
                    else
                        T=T+"0";
                }
                reverse(T.begin(),T.end());
                for(int i=0;i<it;i++)
                    if(T[i]==s[j])
                        j++;
                if(j<n)
                    continue;
                for(int l=0;l<it;l++)
                    for(int r=l;r<it;r++)
                        if(T.substr(l,r-l+1)<s)
                            sum++;
                if(sum==k){
                    cout<<T<<endl;
                    fin=1;
                    break;
                }
            }
            if(fin)
                break;
        }
        if(fin==0)
            cout<<"Impossible"<<endl;
    }
    return 0;
}
