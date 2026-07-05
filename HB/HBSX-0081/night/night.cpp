#include<iostream>
using namespace std;
long long f=0,C,T,s,t,n,m,i,l,a[1000],b[1000],c[1000],k[1000];
void hdx(int cc)
{
    int j,h,e;
    if(f==1)return;
    if(cc==n-m+1){
        h=n+1;e=n*2;
        for(j=1;j<=n;j++){
            c[j+n]=a[j];
        }
        for(j=1;j<=n-m;j++){
            if(k[j]==1){
                e++;
                c[e]=c[h]^c[h+1];
                h=h+2;
            }
            if(k[j]==2){
                h--;
                c[h]=c[e]^c[e-1];
                e=e-2;
            }
        }
        f=1;
        for(j=1;j<=m;j++){
            if(c[h+j-1]!=b[j])f=0;
        }
        if(f==1){
            cout<<"Yes"<<endl;
            for(j=1;j<=n-m;j++){
                cout<<k[j]<<" ";
            }
            cout<<endl;
        }
        return;
    }
    k[cc]=1;
    hdx(cc+1);
    k[cc]=2;
    hdx(cc+1);
    return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
    cin>>C>>T;
    for(l=1;l<=T;l++){
        cin>>n>>m;
        s=0;t=0;
        for(i=1;i<=n;i++){
            cin>>a[i];
            s=s^a[i];
        }
        for(i=1;i<=m;i++){
            cin>>b[i];
            t=t^b[i];
        }
        if(s!=t){
            cout<<"No"<<endl;
            continue;
        }
        if(C<=2){
            f=0;
            hdx(1);
            if(f==0){
                cout<<"No"<<endl;
            }
            continue;
        }
        if(C==3){
            cout<<"Yes"<<endl;
            for(i=1;i<=n-m;i++){
                cout<<"1"<<" ";
                cout<<endl;
            }
            continue;
        }
    }
    return 0;
}
