#include<bits/stdc++.h>
using namespace std;
constexpr bool online=1;
int c,t,n,m,va,vb,vc,vd,lna; string s,ans,dp[2005],cur;
inline string smin(const string&l,const string&r){
    if(l!="2"&&l.size()<=r.size()) return l; else return r;
}
inline int check(){
    if(cur.find(s)==string::npos) return 0;
    int cnt=0;
    for(int i=0;i!=cur.size();++i)
        for(int j=i;j!=cur.size();++j)
            if(cur.substr(i,j-i+1)<s)
                cnt++;
    if(cnt==m) return 1;
    else if(cnt>m) return 2;
    else return 0;
}
inline void dfs(int p){
    int ck=check();
    if(ck==1) ans=smin(ans,cur);
    if(p==15||ck==2) return;
    cur+='0'; dfs(p+1); cur.pop_back();
    cur+='1'; dfs(p+1); cur.pop_back();
}
int main(){
    if(online)
        freopen("string.in","r",stdin),
        freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    /*
    主要的性质就是这个串是一个 01 串。
    前 15pts 就是一个唐题，不用细写。
    
    考虑一种构造方法：在 s 的基础上增量构造。
    于是我们考虑 b 性质：
    此时字典序严格弱序的只有长度 < n 的全 0 串。
    考虑增量：显然只在尾部增加可以覆盖所有的情况。
    首先不断的添加 0，每添加一个 0 贡献就增加 n-1。
    随后如果超了，那么添加一个 1 并继续追加 0。
    容易证明这个策略是最优的。
    敲一份验证一下。容易发现这个策略不够优秀。
    不过确实容易证明后面还要加的部分不会太长。

    注意到一个性质：如果串非全零，那么答案长度是 O(\sqrt k) 级别的。
    原因很简单：O(\sqrt k) 个零必定出现 O(k) 个满足要求的子串。

    观察大样例，发现：
    如果 C 性质有解，那么很有可能是前后缀加0。少数情况下会加 1。
    我们假定答案形如 0[a]1[b]0[c]1[d]。其中 b>=n。
    这个串的子串非常容易统计。
    考虑到 b,c 只有 O(\sqrt) 量级，完全可以爆枚四个参数。
    时间复杂度是不大的，应该随便限制一下枚举范围就行了。

    剩下的是不是都可以这么暴力做一下？万一有分呢？
    */
    if(cin>>c>>t,c<=3){
        while(t--){
            cin>>n>>m>>s; ans="2"; dfs(0);
            if(ans=="2") cout<<"Impossible\n";
            else cout<<ans<<endl;
        }
        return 0;
    }//15pts get
    else if(c<=6){
        while(t--){
            cin>>n>>m>>s; ans="2";
            m-=n*(n+1)/2-1;
            if(m<0||m>0&&n==1){
                cout<<"Impossible\n";
                continue;
            }
            for(int i=1;i<=2000;++i) dp[i]="2";
            for(int i=1;i<=2000;++i){
                string ts="1";
                for(int j=1,k=i;j<=n-1;j++)
                    if(ts+='0',(k-=j)<0) break;
                    else if(dp[k]!="2")dp[i]=smin(dp[i],dp[k]+ts);
            }
            while(m>=0){
                if(dp[m]!="2")ans=smin(ans,s+dp[m]);
                m-=n-1,s+='0';
            }
            cout<<ans<<endl;
        }
        return 0;
    }//15pts get
    else if(c<=9){
        while(t--){
            cin>>n>>m>>s; lna=1e9;
            for(int a=0;a<=50;++a)
                for(int b=n;b<=n*2;++b)
                    for(int c=0;c<=50;++c)
                        for(int d=0;d<=50;++d)
                            if(c){
                                int cnt=0,ln=0,tb=b,td=d;
                                ln=a+b+c+d;
                                cnt+=(ln+ln-a+1)*a/2;
                                cnt+=(b-n+1)*(n-1); b=n-1;
                                ln=b+c+d;
                                cnt+=(ln+ln-b+1)*b/2;
                                ln=c+d;
                                cnt+=(ln+ln-c+1)*c/2;
                                if(d>=n) cnt+=(d-n+1)*(n-1);
                                d=min(d,n-1); cnt+=d*(d+1)/2;
                                b=tb; d=td;
                                if(cnt==m){
                                    if(lna>a+b+c+d){
                                        lna=a+b+c+d;
                                        va=a,vb=b,vc=c,vd=d;
                                    }
                                }
                                else if(cnt>m) break;
                            }
                            else{
                                int cnt=0,cv=b+d,ln;
                                ln=a+b+c+d;
                                cnt+=(ln+ln-a+1)*a/2;
                                cnt+=(cv-n+1)*(n-1);
                                cv=n-1; cnt+=cv*(cv+1)/2;
                                if(cnt==m){
                                    if(lna>a+b+c+d){
                                        lna=a+b+c+d;
                                        va=a,vb=b,vc=c,vd=d;
                                    }
                                }
                                else if(cnt>m) break;
                            }
            if(lna>1000) cout<<"Impossible\n";
            else{
                for(int i=1;i<=va;++i) cout<<"0";
                for(int i=1;i<=vb;++i) cout<<"1";
                for(int i=1;i<=vc;++i) cout<<"0";
                for(int i=1;i<=vd;++i) cout<<"1";
                cout<<endl;
            }
        }
        return 0;
    }//EXP 15pts get
    else if(c<=12){
        while(t--){
            cin>>n>>m>>s; lna=1e9;
            string sa="";
            for(int a=0;a<=10;++a){
                string sb="";
                for(int b=0;b<=10;++b){
                    string sc="";
                    for(int c=0;c<=10;++c){
                        string sd="";
                        for(int d=0;d<=10;++d){
                            cur=sa+s+sb+sc+sd;
                            int t=check();
                            if(t==1){
                                if(lna>a+b+c+d){
                                    lna=a+b+c+d;
                                    va=a,vb=b,vc=c,vd=d;
                                }
                            }
                            else if(t==2) break;
                            sd+="1";
                        }
                        sc+="0";
                    }
                    sb+='1';
                }
                sa+='0';
            }
            if(lna>1000) cout<<"Impossible\n";
            else{
                for(int i=1;i<=va;++i) cout<<"0";
                cout<<s;
                for(int i=1;i<=vb;++i) cout<<"1";
                for(int i=1;i<=vc;++i) cout<<"0";
                for(int i=1;i<=vd;++i) cout<<"1";
                cout<<endl;
            }
        }
        return 0;
    }//EXP 5pts get
    else if(c<=15){
        while(t--){
            cin>>n>>m>>s; lna=1e9;
            string sa="";
            for(int a=0;a<=20;++a){
                string sb="";
                for(int b=0;b<=10;++b){
                    string sc="";
                    for(int c=0;c<=10;++c){
                        string sd="";
                        for(int d=0;d<=10;++d){
                            cur=sa+s+sb+sc+sd;
                            int t=check();
                            if(t==1){
                                if(lna>a+b+c+d){
                                    lna=a+b+c+d;
                                    va=a,vb=b,vc=c,vd=d;
                                }
                            }
                            else if(t==2) break;
                            sd+="1";
                        }
                        sc+="0";
                    }
                    sb+='1';
                }
                sa+='0';
            }
            if(lna>1000) cout<<"Impossible\n";
            else{
                for(int i=1;i<=va;++i) cout<<"0";
                cout<<s;
                for(int i=1;i<=vb;++i) cout<<"1";
                for(int i=1;i<=vc;++i) cout<<"0";
                for(int i=1;i<=vd;++i) cout<<"1";
                cout<<endl;
            }
        }
        return 0;
    }//EXP 0pts get
    else if(c<=18){
        while(t--){
            cin>>n>>m>>s; lna=1e9;
            string sa="";
            for(int a=0;a<=100;++a){
                string sb="";
                for(int b=0;b<=100;++b){
                    cur=sa+s+sb;
                    int t=check();
                    if(t==1){
                        if(lna>a+b){
                            lna=a+b;
                            va=a,vb=b;
                        }
                    }
                    else if(t==2) break;
                    sb+='1';
                }
                sa+='0';
            }
            if(lna>1000) cout<<"Impossible\n";
            else{
                for(int i=1;i<=va;++i) cout<<"0";
                cout<<s;
                for(int i=1;i<=vb;++i) cout<<"1";
                cout<<endl;
            }
        }
        return 0;
    }//EXP 0pts get
    else if(c<=20){
        while(t--){
            cin>>n>>m>>s; lna=1e9;
            string sa="";
            for(int a=0;a<=100;++a){
                string sb="";
                for(int b=0;b<=100;++b){
                    cur=sa+s+sb;
                    int t=check();
                    if(t==1){
                        if(lna>a+b){
                            lna=a+b;
                            va=a,vb=b;
                        }
                    }
                    else if(t==2) break;
                    sb+='1';
                }
                sa+='0';
            }
            if(lna>1000) cout<<"Impossible\n";
            else{
                for(int i=1;i<=va;++i) cout<<"0";
                cout<<s;
                for(int i=1;i<=vb;++i) cout<<"1";
                cout<<endl;
            }
        }
        return 0;
    }//EXP 0pts get
}