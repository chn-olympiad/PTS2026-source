#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
deque<int> l,s;
queue<int> Q;
int c,t,n,m,a[505],b[505],S[505];
int f[505][505][2];
int p[505][505][2];
void bcz(int x){
    for(int i=1;3*i<=x;++i){
        printf("1 1 2 ");
    }
}
void bcy(int x){
    for(int i=1;3*i<=x;++i){
        printf("2 2 1 ");
    }
}
void quz(int x){
    for(int i=1;3*i<=x;++i){
        printf("2 2 1 ");
    }
    printf("2 ");
}
void quy(int x){
    for(int i=1;3*i<=x;++i){
        printf("1 1 2 ");
    }
    printf("1 ");
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d",&c,&t);
    if(c==1||c == 2){
        while(t--){
            int bj=0;
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++) scanf("%d",&a[i]);
            for(int i=1;i<=m;i++) scanf("%d",&b[i]);
            l.clear();
            for(int i=1;i<=n;++i){
                l.push_back(a[i]);
            }
            int k=n-m;
            for(int i=0;i<(1<<k);++i){
                s=l;
                for(int j=1;j<=k;++j){
                    if(i&(1<<(j - 1))){
                        int u=s.back();
                        s.pop_back();
                        int v=s.back();
                        s.pop_back();
                        s.push_front(u^v);
                    }else{
                        int u=s.front();
                        s.pop_front();
                        int v=s.front();
                        s.pop_front();
                        s.push_back(u^v);
                    }
                }
                bj=1;
                for(int j=1;j<=m;++j){
                    if(s[j-1]!=b[j]){
                        bj=0;
                        break;
                    }
                }
                if(bj==1){
                    printf("Yes\n");
                    for(int j=1;j<=k;++j){
                        if(i&(1<<(j-1))){
                            printf("2 ");
                        }else{
                            printf("1 ");
                        }
                    }
                    printf("\n");
                    break;
                }
            }
            if(bj==0){
                printf("No\n");
            }
        }
    } else if(c==3){
        while(t--) {
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++) scanf("%d",&a[i]);
            for(int i=1;i<=m;i++) scanf("%d",&b[i]);
            int sm=0;
            for(int i=1;i<=n;++i) sm^=a[i];
            if(sm==b[m]){
                printf("Yes\n");
                for(int i=1;i<=n-m;++i){
                    printf("1 ");
                }
                printf("\n");
            }else{
                printf("No\n");
            }
        }
    }else if(c>=4&&c<=6){
        while(t--){
            scanf("%d%d",&n,&m);
            for(int i=1;i<=n;i++) scanf("%d",&a[i]);
            for(int i=1;i<=m;i++) scanf("%d",&b[i]);
            for(int i=1;i<=n;++i){
                S[i]=S[i-1]^a[i];
            }
            if((b[1]^b[2])!=S[n]){
                printf("No\n");
                continue;
            }
            int bj=0;
            for(int L=1;L<=n;++L){
                for(int R=L;R<=n;++R){
                    if((S[R]^S[L-1])==b[1]){
                        if((R-L+1)%3==2){//R去左; M去左
                            int le1=L-1;
                            int le2=n-R;
                            if((le2%3+1)%3!=le1%3) continue;
                            printf("Yes\n");
                            bj = 1;
                            if(le2%2==0){
                                for(int i=1;i*2<=le2;++i) printf("2 ");
                                bcz(le1+le2/2);
                            }else{
                                if(le2==1){
                                    printf("1 2 ");
                                    bcz(le1-1);
                                }
                                if(le2==3){
                                    printf("2 1 2 ");
                                    bcz(le1);
                                }
                                if(le2>=5){
                                    printf("2 2 1 2 ");
                                    for(int i=1;2*i<=(le2-5);++i) printf("2 ");
                                    bcz(le1+1+(le2-5)/2);
                                }
                            }
                            quz(R-L+1);
                            break;
                        } else if((R-L+1)%3==1){//L去右; M在左
                            int le1=L-1;
                            int le2=n-R;
                            if((le1%3+1)%3!=le2%3)continue;
                            printf("Yes\n");
                            bj=1;
                            if(le1%2==0){
                                for(int i=1;i*2<=le1;++i) printf("1 ");
                                bcy(le1/2+le2);
                            }else{
                                if(le1==1){
                                    printf("2 1 ");
                                    bcy(le2-1);
                                }
                                if(le1==3){
                                    printf("1 2 1 ");
                                    bcy(le2);
                                }
                                if(le1>=5){
                                    printf("1 1 2 1 ");
                                    for(int i=1;2*i<=(le1-5);++i) printf("1 ");
                                    bcy((le1-5)/2+1+le2);
                                }
                            }
                            bcz(R-L+1);
                            break;
                        }
                    } else if((S[R]^S[L-1])==b[2]){
                        if((R-L+1)%3==2){//L去右; M去右
                            int le1=L-1;
                            int le2=n-R;
                            if((le1%3+1)%3!=le2%3) continue;
                            printf("Yes\n");
                            bj=1;
                            if(le1%2==0){
                                for(int i=1;i*2<=le1;++i) printf("1 ");
                                bcy(le1/2+le2);
                            }else{
                                if(le1==1){
                                    printf("2 1 ");
                                    bcy(le2-1);
                                }
                                if(le1==3){
                                    printf("1 2 1 ");
                                    bcy(le2);
                                }
                                if(le1>=5){
                                    printf("1 1 2 1 ");
                                    for(int i=1;2*i<=(le1-5);++i) printf("1 ");
                                    bcy((le1-5)/2+1+le2);
                                }
                            }
                            quy(R-L+1);
                            break;
                        }else if((R-L+1)%3==1){//R去左; M在右
                            int le1=L-1;
                            int le2=n-R;
                            if((le2%3+1)%3!=le1%3) continue;
                            printf("Yes\n");
                            bj=1;
                            if(le2%2==0){
                                for(int i=1;i*2<=le2;++i) printf("2 ");
                                bcz(le1+le2/2);
                            }else{
                                if(le2==1){
                                    printf("1 2 ");
                                    bcz(le1-1);
                                }
                                if(le2==3){
                                    printf("2 1 2 ");
                                    bcz(le1);
                                }
                                if(le2>=5){
                                    printf("2 2 1 2 ");
                                    for(int i=1;2*i<=(le2-5);++i) printf("2 ");
                                    bcz(le1+1+(le2-5)/2);
                                }
                            }
                            bcy(R-L+1);
                            break;
                        }
                    }
                }
                if(bj==1){
                    break;
                }
            }
            if(bj==0){
                printf("No\n");
            }else printf("\n");
        }
    }else if(c>=7){
        while(t--){
            scanf("%d%d",&n,&m);
            n-=3;
            m-=3;
            scanf("%*d%*d%*d");
            for(int i=1;i<=n;i++) scanf("%d",&a[i]);
            for(int i=1;i<=n;++i) S[i]=S[i-1]^a[i];
            scanf("%*d%*d%*d");
            for(int i=1;i<=m;i++) scanf("%d",&b[i]);
            memset(f,0,sizeof(f));
            memset(p,0,sizeof(p));
            f[0][0][1]=1;
            for(int i=1;i<=m;++i){
                for(int j=i;j<=n;++j){
                    if(b[i]==a[j]){
                        if(f[i-1][j-1][1]){
                            f[i][j][1]=1;
                            p[i][j][1]=1;
                        }
                    }
                    for(int k=4;k<=j;k+=3){
                        if(b[i]==(S[j]^S[j-k])) 
                            if(f[i-1][j-k][1]||f[i-1][j-k][0]){
                                f[i][j][0]=1;
                                p[i][j][0]=k;
                            }
                    }
                }
            }
            if(f[m][n][0]||f[m][n][1]){
                printf("Yes\n");
                int a=m,b=n;
                int c=f[m][n][1]?1:0;
                while(Q.size()) Q.pop();
                while(c!=1) {
                    int k=p[a][b][c];
                    Q.push(k);
                    a--;
                    b-=k;
                    if(f[a][b][1]) c=1;
                    else c=0;
                }
                int len=Q.size();
                for(int i=0;i<len;++i){
                    int a=Q.front();
                    Q.pop();
                    for(int j=2;3*j<=a;++j){
                        printf("2 2 1 ");
                    }
                    printf("2 2 ");
                }
                for(int i=0;i<len;++i){
                    printf("1 ");
                }
                printf("\n");
            }else{
                printf("No\n");
            }
        }
    }
    return 0;
}


