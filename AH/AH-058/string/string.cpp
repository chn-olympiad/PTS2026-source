#include<iostream>
#include<cstdio>
using namespace std;
int C,n,k;
int v[114514],w[114514],f[114514],pre[114514];
string akioi(int t,int len){
    string s;
    for(int i=0;i<len;i++){
        s+=char(((t>>i)&1)+'0');
    }
    return s;
}
void solve(){
    cin>>n>>k;
    string s;
    cin>>s;
    if(C>=4&&C<=6){
        k-=(n*(n+1)/2)-1;
        if(k<0)return cout<<"Impossible\n",void();
        for(int i=2;i<=n;i++){
            v[i]=i;
            w[i]=i*(i-1)/2;
        }
        for(int i=1;i<=k;i++)f[i]=114514;
        v[1]=1,w[1]=n-1;
        for(int i=1;i<=n;i++){
            for(int j=w[i];j<=k;j++){
                if(f[j]>f[j-w[i]]+v[i]){
                    pre[j]=i;
                    f[j]=f[j-w[i]]+v[i];
                }
            }
        }
        int u=k;
        while(u){
            if(pre[u]==1){
                s="0"+s;
            }else{
                s+="1";
                for(int i=1;i<pre[u];i++){
                    s+="0";
                }
            }
            u-=w[pre[u]];
        }
        cout<<s<<endl;
    }
    if(C>=1&&C<=3){
        for(int i=s.size();i<=15;i++){
            for(int I=0;I<(1<<i);I++){
                string t=akioi(I,i);
                if(t.find(s)==-1){
                    continue;
                }
                int cnt=0;
                for(int l=0;l<i;l++){
                    for(int r=l;r<i;r++){
                        int len=r-l+1;
                        if(t.substr(l,len)<s){
                            cnt++;
                        }
                    }
                }
                //cout<<t<<" "<<cnt<<endl;
                if(cnt==k){
                    return cout<<t<<endl,void();
                }
            }
        }
        cout<<"Impossible\n";
    }
    if(C>=7&&C<=9){
        int a1=1000,a2=1000,a3=1000;
        for(int i=1;i<=200;i++){
            for(int j=s.size();j<=200;j++){
                for(int t=1;t<=200;t++){
                    int tmp=i*(i+1)/2+(t*(t+1))/2+(j*(j+1)/2)-
                    (j-s.size()+1)*(j-s.size()+2)/2+i*(j+t)+(s.size()-1)*t;
                   // cout<<i<<" "<<j<<" "<<t<<" "<<tmp<<endl;
                    if(tmp==k){
                        if(a1+a2+a3>i+j+t){
                            a1=i,a2=j,a3=t;
                        }
                    }
                }
            }
        }
        if(a1+a2+a3!=3000){
            for(int i=1;i<=a1;i++)cout<<0;
            for(int i=1;i<=a2;i++)cout<<1;
            for(int i=1;i<=a3;i++)cout<<0;
            cout<<endl;
            return;
        }else{
            cout<<"Impossible\n";
            return;
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;
    cin>>C>>T;
    while(T--){
        solve();
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
