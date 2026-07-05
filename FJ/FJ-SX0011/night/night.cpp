#include<bits/stdc++.h>
#define MP make_pair
#define GP pair<int,int>
using namespace std;int read();
const int N=255;
int n,m,a[N],b[N],A[N],f[N][3],g[N],Res;
int lf[N][N],rf[N][N];
vector<int> v;int zv[N];
GP F[N][3],RF[N][N][3];int G[N],LF[N][N];
void upd1(int i,int ip,int j,int jp){
    if(!f[j][jp] || f[i][ip]) return;
    f[i][ip]=1;F[i][ip]=MP(abs(i-j),jp);
}
void upd2(int i,int j){
    if(!g[j] || g[i]) return;
    g[i]=1,G[i]=abs(i-j);
}
void Solve(){
    for(int lp=0;lp<=m;lp++){
        for(int i=0;i<=n;i++) f[i][0]=f[i][1]=f[i][2]=0;
        f[0][0]=1;
        for(int i=lp+1;i<=m;i++){
            for(int j=n;j>=0;j--){
                f[j][0]=f[j][1]=f[j][2]=0;
                if(a[j]==b[i]){
                    upd1(j,1,j-1,0);
                    upd1(j,1,j-1,1);
                }
                for(int k=4;k<=j;k+=3){
                    if((A[j]^A[j-k])!=b[i]) continue;
                    upd1(j,0,j-k,0);
                    upd1(j,2,j-k,2);
                    upd1(j,2,j-k,1);
                }
                for(int k=0;k<3;k++)
                    RF[i][j][k]=F[j][k];
            }
        }
        for(int i=1;i<=lp;i++){
            for(int j=n;j>=0;j--){
                f[j][0]=f[j][1]=f[j][2]=0;
                for(int k=2;k<=j;k+=3){
                    if((A[j]^A[j-k])!=b[i]) continue;
                    upd1(j,0,j-k,0);
                    upd1(j,2,j-k,2);
                    upd1(j,2,j-k,1);
                }
                for(int k=0;k<3;k++)
                    RF[i][j][k]=F[j][k];
            }
        }
        if(f[n][0] || f[n][1] || f[n][2]){
            Res=1;v.clear();
            for(int i=1;i<=n-m;i++) v.emplace_back(1);
            int nw=n,np=0;
            for(int i=0;i<3;i++) if(f[n][i]) np=i;
            for(int i=lp;i>=1;i--){
                GP gt=RF[i][nw][np];
                zv[i]=gt.first;np=gt.second;nw-=zv[i];
            }
            for(int i=m;i>=lp+1;i--){
                GP gt=RF[i][nw][np];
                zv[i]=gt.first;np=gt.second;nw-=zv[i];
            }
                        v.clear();//return;
                       /* cout<<n<<' '<<m<<'\n';
                        cout<<lp<<'\n';
                        for(int i=1;i<=m;i++) cout<<zv[i]<<' '; cout<<'\n';
                        int www=0;
                        cout<<A[zv[1]]<<' '<<b[1]<<'\n';*/
                        nw=m+1;
                        for(int i=m;i>=lp+1;i--){
                            if(zv[i]==1){break;}nw=i;}
                        //cout<<nw<<'\n';
                        for(int i=m;i>=nw;i--) v.emplace_back(1);
                        for(int i=nw;i<=m;i++){
                            int x=4,y=zv[i];
                            while(x<y){
                                v.emplace_back(2);
                                v.emplace_back(1);x+=3;
                            }x=(zv[i]+2)/3;
                            while(x--) v.emplace_back(2);
                        }
                        for(int i=1;i<=lp;i++){
                            int y=(zv[i]-2)/3;
                            while(y--){
                                v.emplace_back(2);
                                v.emplace_back(1);
                            }y=(zv[i]+1)/3;
                            while(y--) v.emplace_back(2);
                        }
                        nw=lp;
                        for(int i=lp+1;i<=m;i++){
                            if(zv[i]==1){break;}nw=i;
                        }if(nw==m) nw=lp;
                        //cout<<nw<<'\n';
                        for(int i=lp+1;i<=nw;i++) v.emplace_back(2);
                        for(int i=nw;i>=lp+1;i--){
                            int x=4,y=zv[i];
                            while(x<y){
                                v.emplace_back(1);
                                v.emplace_back(2);x+=3;
                            }x=(zv[i]+2)/3;
                            while(x--) v.emplace_back(1);
                        }
            return;
        }
    }//return;
    for(int o=1;o<=n;o++){
        for(int i=0;i<=n;i++) g[i]=lf[0][i]=0;
        g[o]=lf[0][o]=1;
        for(int i=1;i<=m;i++){
            for(int j=n;j>=0;j--){
                g[j]=0;
                for(int k=2;k<=j;k+=3){
                    if((A[j]^A[j-k])!=b[i]) continue;
                    upd2(j,j-k);
                }lf[i][j]=g[j],LF[i][j]=G[j];
            }
        }
        for(int i=1;i<=n+1;i++) f[i][0]=f[i][1]=f[i][2]=rf[m+1][i]=0;
        f[o+1][0]=rf[m+1][o+1]=1;
        for(int i=m;i>=1;i--){
            for(int j=1;j<=n+1;j++){
                f[j][0]=f[j][1]=f[j][2]=0;
                if(a[j]==b[i]){
                    upd1(j,1,j+1,0);
                    upd1(j,1,j+1,1);
                }
                for(int k=4;j+k<=n+1;k+=3){
                    if((A[j-1]^A[j+k-1])!=b[i]) continue;
                    upd1(j,0,j+k,0);upd1(j,2,j+k,2);upd1(j,2,j+k,1);
                }
                rf[i][j]=0;
                for(int k=0;k<3;k++){
                    if(!f[j][k]){RF[i][j][k]=MP(-1,0);continue;}
                    rf[i][j]=1,RF[i][j][k]=F[j][k];
                }
            }
        }
        for(int l=2;l<=o+1;l++){
            for(int r=o;r<n;r++){
                if(l>r) continue;
                int ls=l-1,rs=n-r;
                int lp=(ls+300000-rs)%3;
                if(lp!=1) continue;
                for(int p=1;p<=m;p++){
                    if(b[p]!=(A[n]^A[r]^A[l-1])) continue;
                    if(lf[p-1][r] && rf[p+1][l]){
                        Res=1;
                        int nw=r;
                        for(int i=p-1;i>=1;i--){
                            zv[i]=LF[i][nw];nw-=LF[i][nw];}
                        nw=l;int np=1;
                        for(int i=0;i<3;i++) if(RF[p+1][l][i].first>=0) np=i;
                        for(int i=p+1;i<=m;i++){
                            zv[i]=RF[i][nw][np].first;
                            np=RF[i][nw][np].second;nw+=zv[i];
                        }
                        //cout<<n<<','<<m<<' '<<p<<'\n';
                        //for(int i=1;i<=m;i++) cout<<zv[i]<<' '; cout<<'\n';
                        v.clear();
                        nw=m+1;
                        for(int i=m;i>=p+1;i--){
                            if(zv[i]==1){break;}nw=i;}
                        for(int i=m;i>=nw;i--) v.emplace_back(1);
                        for(int i=nw;i<=m;i++){
                            int x=4,y=zv[i];
                            while(x<y){
                                v.emplace_back(2);
                                v.emplace_back(1);x+=3;
                            }x=(zv[i]+2)/3;
                            while(x--) v.emplace_back(2);
                        }
                        for(int i=1;i<=p-1;i++){
                            int y=(zv[i]-2)/3;
                            while(y--){
                                v.emplace_back(2);
                                v.emplace_back(1);
                            }y=(zv[i]+1)/3;
                            while(y--) v.emplace_back(2);
                        }v.emplace_back(2);
                        nw=p;
                        for(int i=p+1;i<=m;i++){
                            if(zv[i]==1){break;}nw=i;
                        }if(nw==m) nw=p;
                        for(int i=p+1;i<=nw;i++) v.emplace_back(2);
                        for(int i=nw;i>=p+1;i--){
                            int x=4,y=zv[i];
                            while(x<y){
                                v.emplace_back(1);
                                v.emplace_back(2);x+=3;
                            }x=(zv[i]+2)/3;
                            while(x--) v.emplace_back(1);
                        }//return;
                        //cout<<ls<<' '<<rs<<'\n';
                        while(ls<=rs-3){
                            v.emplace_back(1);
                            v.emplace_back(2);
                            v.emplace_back(2);rs-=3;
                        }
                        //cout<<ls<<' '<<rs<<'\n';
                            for(int i=p;i<=p;i++){
                                int y=(ls+rs*2-4)/3;int x=y;
                                while(y--){v.emplace_back(1);v.emplace_back(2);}
                                y=2+x-rs;
                                while(y--) v.emplace_back(1);
                            }
                        return;
                    }
                }
            }
        }
    }
}
/*void valid(){
	int T;cin>>T;
    	string str1,str2;
    	freopen("night5.ans","r",stdin);
    	for(int i=1;i<=500000;i++){
    		char c=getchar();
    		if(c=='Y' || c=='N') str1+=c;
    	}
    	freopen("night.out","r",stdin);
    	for(int i=1;i<=500000;i++){
    		char c=getchar();
    		if(c=='Y' || c=='N') str2+=c;
    	}
    	cout<<str1.size()<<'\n';
    	cout<<str2.size()<<'\n';
    	if(str1==str2){
    	cout<<"Yeah!";exit(0);
	}cout<<"?\n";
	for(int I=0;I<T;I++){
    		if(str1[I]!=str2[I]){
    			cout<<I+1<<' '<<str1[I]<<' '<<str2[I]<<'\n';
    			exit(0);
		}
	}
}*/
signed main(){
    //valid();
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    read();int T=read();while(T--){
        n=read();m=read();int w=0;
        for(int i=1;i<=n;i++){a[i]=read();w^=a[i];}
        for(int i=1;i<=m;i++){b[i]=read();w^=b[i];}
        for(int i=1;i<=n;i++){A[i]=A[i-1]^a[i];}
        if(w){printf("No\n");continue;}
        if(m==1){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++) printf("1 ");
            printf("\n");continue;
        }
        Res=0;
        Solve();
        for(int i=1,j=n;i<j;i++,j--) swap(a[i],a[j]);
        for(int i=1,j=m;i<j;i++,j--) swap(b[i],b[j]);
        for(int i=1;i<=n;i++){A[i]=A[i-1]^a[i];}
        if(!Res){
            Solve();
            for(int i=0;i<v.size();i++) v[i]^=3;
        }
        if(!Res){printf("No\n");continue;}
        //cout<<n-m<<' ';
        printf("Yes\n");
        int ls=v.size();
        for(int i=ls-1;i>=0;i--) printf("%d ",v[i]);
        printf("\n");
        //if(T<=43) break;
    }
    return 0;
}
int read(){
    int Ca=0;char Cr=' ';
    while(Cr<'0' || Cr>'9'){Cr=getchar();}
    while(Cr>='0' && Cr<='9'){Ca=Ca*10+(Cr-'0');Cr=getchar();}
    return Ca;
}
