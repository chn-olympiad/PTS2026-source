#include<bits/stdc++.h>
using namespace std;
const int N=200+10;
int testcase,n,m;
char str[N],strtmp[N];

void test(){
    cin>>n>>m>>str;
    if(testcase<=3){
        int w=0;for(int i=0;i<n;i++)w=w|((str[i]=='1')<<i);
        for(int i=n;i<=15;i++){
            strtmp[i]=0;
            for(int j=(1<<i)-1;j>=0;j--){
                //cout<<"???"<<j<<endl;
                bool flag=0;int cnt=0;
                for(int l=0;l+n-1<i;l++)if(((j>>l)&((1<<n)-1))==w){flag=1;break;}
                if(!flag)continue;
                for(int u=0;u<i;u++)strtmp[u]=((j>>u)&1)+'0';
                //cout<<"\t"<<strtmp<<endl;
                for(int l=0,r;l<i;l++){
                    r=0;while(l+r<i&&strtmp[l+r]==str[r]){
                        //cout<<"\t"<<l+r<<','<<r<<":  "<<strtmp[l+r]<<','<<str[r]<<endl;
                        r++;
                    }
                    if(strtmp[l+r]<str[r])cnt+=(i-l);
                    else cnt+=r-(r==n);
                    //cout<<"\t"<<l<<' '<<r<<": "<<cnt<<endl;
                }
                if(cnt==m){cout<<strtmp<<'\n';return;}
            }
        }
        cout<<"Impossible\n";return;
    }
    if(testcase<=6){
        if(n*(n+1)/2>m+1){cout<<"Impossible\n";return;}
        m-=(n*(n+1)/2-1);int mx=100000;
        int tlen=n,pos=0,cc=0,tn=n-1,tm=m;
        while(tn>=1&&m){
            while(m>=(tn*(tn+1))/2){
                m-=tn*(tn+1)/2;
                tlen+=tn+1;
            }
            tn--;
        }mx=tlen+n;m=tm;
        while((cc+1)*(n-1)<=tm){
            cc++;tlen=cc;tn=n-1;m=tm-(n-1)*cc;
            while(tn>=1&&m){
                while(m>=(tn*(tn+1))/2){
                    m-=tn*(tn+1)/2;
                    tlen+=tn+1;
                }
                tn--;
            }
            if(mx>tlen+n)mx=tlen+n,pos=cc;
        }
        m=tm-pos*(n-1);tn=n-1;
        for(int i=1;i<=pos+n;i++)cout<<0;
        while(tn>=1&&m){
            while(m>=(tn*(tn+1))/2){
                m-=tn*(tn+1)/2;
                cout<<1;for(int i=1;i<=tn;i++)cout<<0;
            }
            tn--;
        }
        //cout<<"\n"<<t<<","<<m<<endl;
        cout<<"\n";return;
    }cout<<"Impossible\n";
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    int t;cin>>testcase>>t;while(t--)test();
    return 0;
}
