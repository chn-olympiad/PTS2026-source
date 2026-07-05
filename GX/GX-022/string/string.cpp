#include<bits/stdc++.h>
using namespace std;
int C,T;
int N,K;
int sum[2010];
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&C,&T);
    for(int i=1;i<=2000;i++) sum[i]=sum[i-1]+i;
    if(4<=C&&C<=6)
    {
        while(T--)
        {
            scanf("%d%d",&N,&K);
            //cout<<N<<" "<<K<<endl;
            for(int i=1;i<=N-1;i++) K+=i;
            string s;cin>>s;
            int a=K/(N-1),b=K%(N-1);
            string ans="";
            //cout<<K<<" "<<a<<endl;
            for(int i=1;i<=a;i++) ans+="0";
            for(int i=N-1;i>=1;i--)
                while(b>=sum[i])
                {
                    //cout<<b<<" "<<sum[i]<<endl;
                    ans+="1";
                    for(int j=1;j<=i;j++) ans+="0";
                    b-=sum[i];
                }
            if(b==0) cout<<ans<<endl;
            else cout<<"Impossible"<<endl;
        }
    }
    return 0;
}
