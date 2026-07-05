#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,lst[2222],f[2222];
string s;
int f0(int m){
    if(m>=n) return (n-1)*m-(n-1)*(n-2)/2;
    else return m*(m+1)/2;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>k>>s;
        if(k<n*(n-1)/2){
            cout<<"Impossible\n";
            continue;
        }
        bool flag0=1,flag1=1,flag01=1;
        for(int i=0;i<n;i++){
            flag0&=(s[i]=='0');
            flag1&=(s[i]=='1');
            flag01&=(flag0||s[i]=='1');
        }
        if(flag0)
        {
            memset(f,0x3f,sizeof(f));
            f[0]=0;
            for(int i=1;f0(i)<=k;i++){
                for(int j=k;j>=f0(i);j--){
                    if(f[j]>f[j-f0(i)]+i+1){
                        f[j]=min(f[j],f[j-f0(i)]+i+1);
                        lst[j]=i;
                    }
                }
            }
            //cout<<f[k]<<'\n';
            while(k){
                for(int i=1;i<=lst[k];i++) cout<<0;
                k-=f0(lst[k]);
                if(k) cout<<1;
            }
            cout<<'\n';
        }
    }
    return 0;
}
