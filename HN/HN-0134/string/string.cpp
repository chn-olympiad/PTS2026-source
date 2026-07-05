/*
我常常追忆过去

生命瞬间定格在脑海，我将背后的时间裁剪，折叠……后面忘了。
*/
#include<bits/stdc++.h>
using namespace std;
int type,n,k;
string str,tmp;
queue<tuple<string,int,bool> > que;
const int N=3000;
int dp[505][N+5][2][2],f[N+5][2];
tuple<int,int,int> op[N+5][2];
tuple<int,int,int,int,int> from[505][N+5][2][2];
void solve(){
    cin>>n>>k>>str;
    if(type<=3){
        while(!que.empty()) que.pop();
        que.push({"",0,0});
        while(!que.empty()){
            tuple<string,int,bool> ccf=que.front();
            que.pop();
            string tmp=get<0>(ccf);
            bool flag1=get<2>(ccf),flag2=get<2>(ccf);
            int num1=get<1>(ccf),num2=get<1>(ccf);
            tmp+='0';
            for(int i=0;i<tmp.size();++i){
                if(tmp.substr(i)<str){
                    ++num1;
                }
                else if(tmp.substr(i)==str){
                    flag1=true;
                }
            }
            if(flag1&&num1==k){
                cout<<tmp<<"\n";
                return;
            }
            if(tmp.size()<=15&&num1<k){
                que.push({tmp,num1,flag1});
            }
            tmp[tmp.size()-1]='1';
            for(int i=0;i<tmp.size();++i){
                if(tmp.substr(i)<str){
                    ++num2;
                }
                else if(tmp.substr(i)==str){
                    flag2=true;
                }
            }
            if(flag2&&num2==k){
                cout<<tmp<<"\n";
                return;
            }
            if(tmp.size()<=15&&num2<k){
                que.push({tmp,num2,flag2});
            }
        }
        cout<<"Impossible\n";
        return;
    }
    int p=n;
    for(int i=0;i<n;++i){
        if(str[i]=='1'){
            p=i;
            break;
        }
    }
    if(p==n){
        f[0][0]=0;
        f[0][1]=1e9;
        op[0][0]={-1,-1,-1};
        for(int i=1;i<=k;++i){
            f[i][0]=f[i][1]=1e9;
            for(int j=1;;++j){
                int num=(j<n?(((j+1)*j)>>1):(j+1)*(n-1)-(((n-1)*n)>>1));
                if(num>i) break;
                if(f[i-num][0]+j+1<f[i][0]){
                    f[i][0]=f[i-num][0]+j+1;
                    op[i][0]={j,i-num,0};
                }
                if(f[i-num][1]+j+1<f[i][0]){
                    f[i][1]=f[i-num][1]+j+1;
                    op[i][1]={j,i-num,1};
                }
                if(j>=n){
                    if(f[i][0]<f[i][1]){
                        op[i][1]=op[i][0];
                        f[i][1]=f[i][0];
                    }
                }
            }
        }
        if(f[k][1]>114514191){
            cout<<"Impossible\n";
            return;
        }
        int pos=k,otto=1;
        string ans;
        while(pos){
            for(int j=0;j<get<0>(op[pos][otto]);++j) ans+='0';
            ans+='1';
            pos=get<1>(op[pos][otto]);
            otto=get<2>(op[pos][otto]);
        }
        ans.pop_back();
        reverse(ans.begin(),ans.end());
        cout<<ans<<"\n";
        return;
    }/*
    if(p==0){
        for(int i=0;i<=400;++i){
            for(int j=0;j<=k;++j){
                dp[i][j][0][0]=dp[i][j][0][1]=dp[i][j][1][1]=dp[i][j][1][0]=0;
            }
        }
        dp[0][0][0][0]=dp[0][0][1][0]=1;
        from[0][0][0][0]=from[0][0][1][0]={-1,-1,-1,-1,-1};
        for(int i=0;i<=400;++i){
            for(int j=0;j<=k;++j){
                if(!dp[i][j][0][0]&&!dp[i][j][0][1]&&!dp[i][j][1][0]&&!dp[i][j][1][1]){
                    continue;
                }
                //cout<<i<<" "<<j<<"\n";
                for(int l=1;l+i<=400;++l){
                    int num=(l<n?(((j+l)*l)>>1):(l+1)*(n-1)-(((n-1)*n)>>1))+i*min(l,n-1);
                    if(j+num<=k){
                        if(dp[i][j][0][0]){
                            dp[i+l][j+num][1][l>=n]=1;
                            from[i+l][j+num][1][l>=n]={l,i,j,0,0};
                        }
                        if(dp[i][j][0][1]){
                            dp[i+l][j+num][1][1]=1;
                            from[i+l][j+num][1][1]={l,i,j,0,1};
                        }
                    }
                    num=((l*(l+1))>>1)+l*i;
                    if(j+num<=k){
                        if(dp[i][j][1][0]){
                            dp[i+l][j+num][0][0]=1;
                            from[i+l][j+num][0][0]={l,i,j,1,0};
                        }
                        if(dp[i][j][1][1]){
                            dp[i+l][j+num][0][1]=1;
                            from[i+l][j+num][0][1]={l,i,j,1,1};
                        }
                    }
                }
            }
        }   
        int p1=0,p2=0,p3=0,p4=0;
        for(int i=1;i<=400;++i){
            if(dp[i][k][0][1]){
                p1=i;
                p2=k;
                p3=0;
                p4=1;
                break;
            }
            if(dp[i][k][1][1]){
                p1=i;
                p2=k;
                p3=1;
                p4=1;
                break;
            }
        }   
        if(p1==0){
            cout<<"Impossible\n";
            return;
        }   
        cout<<p1<<" "<<p2<<" "<<p3<<" "<<p4<<"\n";
        string ans;
        while(p1){
            ans+=string(get<0>(from[p1][p2][p3][p4]),p3+'0');
            p1=get<1>(from[p1][p2][p3][p4]);
            p2=get<2>(from[p1][p2][p3][p4]);
            p3=get<3>(from[p1][p2][p3][p4]);
            p4=get<4>(from[p1][p2][p3][p4]);
            //cout<<p1<<" "<<p2<<" "<<p3<<" "<<p4<<"\n";
        }
        cout<<ans<<"\n";
        return;
    }       */
}           
int main(){ 
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int Tcases=1;
    cin>>type>>Tcases;
    while(Tcases--) solve();
    return 0;
}           
/*

7 1
7 1997
1111111
000000000000000000000000000000000000000000000001111111100000000

*/