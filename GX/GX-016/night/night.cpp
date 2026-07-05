#include<bits/stdc++.h>
using namespace std;

int n,m,c2,t,ans=0;
long long a[400],b[400],c[400],d[400],e[400],c1[400],d1[400];
int zf[600];
void aqw(int fa,int sz,int cs){
    if(cs==n-m){
//     cout<<"--3\n";
//     cout<<"-2\n";
        int f=1;
        if(sz==1){
            for(int i=1;i<=m;i++){
                if(c[i]!=b[i]){
                    f=0;
                    break;
                }
            }
        }else {
            for(int i=1;i<=m;i++){
                if(d[i]!=b[i]){
                    f=0;
                    break;
                }
            }
        }
        if(f==1){
            cout<<"Yes"<<endl;
            for(int i=0;i<cs;i++){
                cout<<zf[i]+1<<" ";
            }
            cout<<endl;
            ans=1;

            return;
        }
        return;
    }
    else if(ans==1){
        return;
    }else{
        if(fa==1&&sz==1){
            d[n-cs-1]=(c[1]^c[2]);
            for(int i=1;i<=n-cs-2;i++){
                d[i]=c[i+2];
            }
            for(int i=1;i<=n-cs;i++){
                c1[i]=c[i],d1[i]=d[i];
            }
            if(cs!=n-m-1){
                zf[cs]=0;
                aqw(1,2,cs+1);
                for(int i=1;i<=n-cs;i++){
                    c[i]=c1[i],d[i]=d1[i];
                }
                zf[cs]=0;
                aqw(2,2,cs+1);
            }
            else zf[cs]=0,aqw(1,2,cs+1);
            for(int i=1;i<=n-cs;i++){
                    c[i]=c1[i],d[i]=d1[i];
                }
        }else if(fa==2&&sz==1){
            d[1]=(c[n-cs]^c[n-cs-1]);
            for(int i=2;i<=n-cs-1;i++){
                d[i]=c[i-1];
            }
            for(int i=1;i<=n-cs;i++){
                c1[i]=c[i],d1[i]=d[i];
            }
            if(cs!=n-m-1){
                zf[cs]=1;
                aqw(1,2,cs+1);
                for(int i=1;i<=n-cs;i++){
                    c[i]=c1[i],d[i]=d1[i];
                }
                zf[cs]=1;
                aqw(2,2,cs+1);
            }
            else zf[cs]=1,aqw(2,2,cs+1);
            for(int i=1;i<=n-cs;i++){
                    c[i]=c1[i],d[i]=d1[i];
                }
        }else if(fa==1&&sz==2){
            c[n-cs-1]=(d[1]^d[2]);
            for(int i=1;i<=n-cs-2;i++){
                c[i]=d[i+2];
            }
            for(int i=1;i<=n-cs;i++){
                c1[i]=c[i],d1[i]=d[i];
            }
            if(cs!=n-m-1){
                zf[cs]=0;
                aqw(1,1,cs+1);
                for(int i=1;i<=n-cs;i++){
                    c[i]=c1[i],d[i]=d1[i];
                }
                zf[cs]=0;
                aqw(2,1,cs+1);
            }
            else zf[cs]=0,aqw(2,1,cs+1);
            for(int i=1;i<=n-cs;i++){
                    c[i]=c1[i],d[i]=d1[i];
                }
        }else if(fa==2&&sz==2){
            c[1]=(d[n-cs]^d[n-cs-1]);
            for(int i=2;i<=n-cs-1;i++){
                c[i]=d[i-1];
            }
            for(int i=1;i<=n-cs;i++){
                c1[i]=c[i],d1[i]=d[i];
            }
            if(cs!=n-m-1){
                zf[cs]=1;
                aqw(1,1,cs+1);
                for(int i=1;i<=n-cs;i++){
                    c[i]=c1[i],d[i]=d1[i];
                }
                zf[cs]=1;
                aqw(2,1,cs+1);
            }
            else zf[cs]=1,aqw(2,1,cs+1);
            for(int i=1;i<=n-cs;i++){
                    c[i]=c1[i],d[i]=d1[i];
                }
        }
    }

}
int main(){
    freopen("night.in","r",stdin);
//    freopen("night1.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c2>>t;
    while(t--){
//        cout<<endl<<"t= "<<t<<":"<<endl<<endl;
        ans=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            c[i]=a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(n==m){
            ans=1;
            for(int i=1;i<=n;i++){
                if(a[i]!=b[i]){
                    ans=0;
                    break;
                }
            }
            if(ans==1){
                cout<<"Yes"<<endl<<endl;
            }else{
                cout<<"No"<<endl;
            }

        }else{
            aqw(1,1,0);
            for(int i=1;i<=n;i++)c[i]=a[i];
            aqw(2,1,0);
            if(ans==0){
                cout<<"No"<<endl;
            }
        }

 //       cout<<"---\n";
    }
    return 0;
}
