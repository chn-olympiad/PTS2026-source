#include<bits/stdc++.h>
using namespace std;

bool bg;
int C;
namespace GSK{
template<typename T>
void read(T &a){
    a=0;char c;int f=1;
    while(!isdigit(c=getchar()))if(c=='-')f=-1;
    do a=a*10+c-'0';
    while(isdigit(c=getchar()));
    a*=f;
}
int n,K,p;
const int MAXN=52,MAXK=2002;
char s[MAXN];
vector<vector<vector<bool>>> f[2][2];
// whether contain original ; 000 1s length reached?
vector<vector<vector<bool>>> g[2];
// whether contain
void main(){
    read(n),read(K);
    scanf("%s",s+1);
    if(C<=3){
        string str="";
        for(int i=1;i<=n;++i){
            str+=s[i];
        }
        for(int i=n;i<=15;++i){
            for(int mask=0;mask<1<<i;++mask){
                int resK=0;bool ok=0;
                for(int l=0;l<i;++l){
                    string tmp;
                    for(int r=l;r<i;++r){
                        tmp+='0'+(mask>>r&1);
                        resK+=tmp<str;
                        ok|=tmp==str;
                    }
                }
                if(resK==K&&ok){
                    for(int j=0;j<i;++j)printf("%d",mask>>j&1);
                    puts("");
                    return;
                }
            }
        }
        puts("Impossible");
        return;
    }
    if(C>=4&&C<=9){
        //p is the most same prefix
        p=1;while(p+1<=n&&s[p+1]==s[1])++p;
        int U=min(n+K,K/n*5);
        U=50000000/(K+1)/(n+2)/4;
        for(int l=0;l<=1;++l){
            for(int o=0;o<=1;++o){
                f[l][o].clear();
                f[l][o].resize(U+1,vector<vector<bool>>(K+1,vector<bool>(n+2,false)));   
            }
        }
        if(p==n)f[0][0][0][0][0]=1;
        else f[0][1][0][0][0]=1;
        for(int i=1;i<=U;++i){
            for(int j=0;j<=K;++j)for(int l=0;l<=1;++l)for(int k=0;k<=p+1;++k)for(int o=0;o<=1;++o)if(f[l][o][i-1][j][k]){
                int addj;
                if(s[1]=='0'){
                    if(p==n){
                        // next 0
                        addj=min(k+1,n-1);
                        if(j+addj<=K)f[l||k+1>=n][o][i][j+addj][min(p+1,k+1)]=true;
                        // next 1
                        addj=0;
                        if(j+addj<=K)f[l||0>=n][o][i][j+addj][0]=true;
                    }
                }else{
                    if(p==n){
                        // next 0
                        addj=i;
                        if(j+addj<=K)f[l][1][i][j+addj][0]=true;
                        // next 1
                        addj=k+1<=n-1?k+1+(o?i-(k+1):0):n-1;
                        if(j+addj<=K)f[l||k+1>=n][o][i][j+addj][min(p+1,k+1)]=true;
                    }
                }
            }
            int L=1,O,I=i,J=K,KK=-1;
            for(int k=0;k<=p+1;++k){
                if(f[1][0][i][K][k]){
                    O=0,KK=k;
                    break;
                }
                if(f[1][1][i][K][k]){
                    O=1,KK=k;
                    break;
                }
            }
            if(KK!=-1){
                // printf("len=%d\n",i);
                while(I>0){
                    // printf("zs %d %d %d %d %d - i %d -\n",I,J,KK,L,O,i);
                    assert(f[L][O][I][J][KK]);
                    bool fl=0;
                    for(int j=0;j<=K&&!fl;++j)for(int l=0;l<=1&&!fl;++l)for(int k=0;k<=p+1&&!fl;++k)
                    for(int o=0;o<=1&&!fl;++o)if(f[l][o][I-1][j][k]){
                        int addj;
                        if(s[1]=='0'){
                            if(p==n){
                                // next 0
                                addj=min(k+1,n-1);
                                if((l||k+1>=n)==L&&o==O&&j+addj==J&&min(p+1,k+1)==KK){
                                    L=l;O=o;J=j;KK=k;I-=1;fl=1;
                                    putchar('0');
                                    break;
                                }
                                // next 1
                                addj=0;
                                if((l||0>=n)==L&&o==O&&j+addj==J&&0==KK){
                                    L=l;O=o;J=j;KK=k;I-=1;fl=1;
                                    putchar('1');
                                    break;
                                }
                            }
                        }else{
                            if(p==n){
                                // next 0
                                addj=I;
                                if(l==L&&1==O&&j+addj==J&&0==KK){
                                    L=l;O=o;J=j;KK=k;I-=1;fl=1;
                                    putchar('0');
                                    break;
                                }
                                // next 1
                                addj=k+1<=n-1?k+1+(o?I-(k+1):0):n-1;
                                if((l||k+1>=n)==L&&o==O&&j+addj==J&&min(p+1,k+1)==KK){
                                    L=l;O=o;J=j;KK=k;I-=1;fl=1;
                                    putchar('1');
                                    break;
                                }
                            }
                        }
                    }
                }
                puts("");
                return;
            }
        }
        puts("Impossible");
        return;
    }
    if(C>=10&&C<=12){
        //p is the most same prefix
        p=1;while(p+1<=n&&s[p+1]==s[1])++p;
        int U=min(n+K,K/n*3);
        U=50000000/(K+1)/(n+2)/4;
        for(int l=0;l<=1;++l){
            for(int o=0;o<=1;++o){
                f[l][o].clear();
                f[l][o].resize(U+1,vector<vector<bool>>(K+1,vector<bool>(n+2,false)));   
            }
            g[l].clear();
            g[l].resize(U+1,vector<vector<bool>>(K+1,vector<bool>(n+2,false)));   
        }
        g[0][0][0][0]=1;
        for(int i=1;i<=U;++i){
            // printf("i %d\n",i);
            auto calc=[&](int I,int x,int o){
                if(x<p)return x;
                if(x>p)return I;
                return o?n-1:I;
            };
            for(int j=0;j<=K;++j)for(int l=0;l<=1;++l)for(int k=0;k<=n;++k)for(int o=0;o<=1;++o)if(f[l][o][i-1][j][k]){
                // next 0
                int addj;
                addj=calc(i,k+1,o);
                if(j+addj<=K){
                    f[l||(k+1>=p&&o)][o][i][j+addj][min(k+1,n)]=1;
                    if((l||(k+1>=p&&o))==1&&(o==0)&&i==40&&j+addj==364&&min(k+1,n)==717){
                        puts("fads");
                        exit(0);
                    }
                }
                //next 1
                g[l][i][j][1]=1;
            }
            for(int j=0;j<=K;++j)for(int l=0;l<=1;++l)for(int k=0;k<=n;++k)if(g[l][i-1][j][k]){
                // next 0
                int addj;
                addj=calc(i,1,k>=n-p);
                if(j+addj<=K){
                    f[l||(1>=p&&k>=n-p)][k>=n-p][i][j+addj][1]=1;
                    // if((l||(1>=p&&o))==1&&((k>=n-p)==0)&&i==40&&j+addj==364&&min(k+1,n)==717){
                    //     puts("fads");
                    //     exit(0);
                    // }
                }
                // next 1
                g[l][i][j][min(k+1,n)]=1;
            }
            int L=1,O,I=i,J=K,KK=-1,fl;
            for(int k=0;k<=n;++k){
                if(f[1][0][i][K][k]){
                    O=0,KK=k,fl=0;
                    break;
                }
                if(f[1][1][i][K][k]){
                    O=1,KK=k,fl=0;
                    break;
                }
            }
            for(int k=0;k<=n;++k){
                if(g[1][i][K][k]){
                    KK=k,fl=1;
                    break;
                }
            }
            if(KK!=-1){
                // printf("len=%d\n",i);
                string oans;
                while(I>0){
                    // printf("now %d %d %d %d %d | %d\n",L,O,I,J,KK,fl);
                    // if(!fl)assert(f[L][O][I][J][KK]);
                    // else assert(g[L][I][J][KK]);
                    bool ok=0;
                    for(int j=0;j<=K&&!ok;++j)for(int l=0;l<=1&&!ok;++l)for(int k=0;k<=n&&!ok;++k)for(int o=0;o<=1&&!ok;++o)if(f[l][o][I-1][j][k]){
                        // next 0
                        int addj;
                        addj=calc(I,k+1,o);
                        if(j+addj<=K){
                            if(L==(l||(k+1>=p&&o))&&o==O&&j+addj==J&&min(k+1,n)==KK&&fl==0){
                                // puts("A");
                                L=l,O=o,I-=1,J=j,KK=k,fl=0;
                                oans+='0';
                                ok=1;break;
                            }
                        }
                        //next 1
                        if(l==L&&j==J&&KK==1&&fl==1){
                                // puts("B");
                            L=l,O=o,I-=1,J=j,KK=k,fl=0;
                                oans+='1';
                            ok=1;break;
                        }
                    }
                    for(int j=0;j<=K&&!ok;++j)for(int l=0;l<=1&&!ok;++l)for(int k=0;k<=n&&!ok;++k)if(g[l][I-1][j][k]){
                        // next 0
                        int addj;
                        addj=calc(I,1,k>=n-p);
                        if(j+addj<=K){
                            if(L==(l||(1>=p&&k>=n-p))&&(k>=n-p)==O&&j+addj==J&&1==KK&&fl==0){
                                // puts("C");
                                oans+='0';
                                L=l,I-=1,J=j,KK=k,fl=1;
                                ok=1;break;
                            }
                        }
                        // next 1
                        if(l==L&&j==J&&min(k+1,n)==KK&&fl==1){
                                // puts("D");
                                oans+='1';
                            L=l,I-=1,J=j,KK=k,fl=1;
                            ok=1;break;
                        }
                    }
                }
                cout<<oans<<'\n';
                // string str="";
                // for(int i=1;i<=n;++i)str+=s[i];
                // bool ok=0;int resK=0;
                // for(int l=0;l<oans.size();++l){
                //     string tmp;
                //     for(int r=l;r<oans.size();++r){
                //         tmp+=oans[r];
                //         ok|=tmp==str;
                //         resK+=tmp<str;
                //     }
                // }
                // assert(resK==K);
                // assert(ok);
                return;
            }
        }
        puts("Impossible");
        return;
    }
}
}
bool ed;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;cin>>C>>T;
    while(T--)GSK::main();
    // cerr<<"Time "<<(double)clock()/CLOCKS_PER_SEC<<endl;
    // cerr<<"Memo "<<(&ed-&bg)/1024.0/1024<<endl;
    return 0;
}