#include<bits/stdc++.h>
#define int long long
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Fol(i,a,b) for(int i=b;i>=a;i--)
#define eb emplace_back
#define pb push_back
#define PII pair<int,int>
#define bug(a) cout<<" ( "<<#a<<" : "<<a<<" ) ";
#define bugln(a) cout<<" ( "<<#a<<" : "<<a<<" )\n";
#define bugg cout<<" --Debug ";
#define buggln cout<<" --Debug\n";
using namespace std;

const int M=5000+10,ha=998244353;

int c,T;
int n;
vector<int>t[M];
int siz[M],h_son[M],l_hs[M],sum_hson[M],fa[M];
//l_hs means the length of heaviest son
//sum_son means the total amount of son' l_hs
int ans;

int ksm(int a,int b){
    int r=1;
    while(b){
        if(b&1)(r*=a)%=ha;
        (a*=a)%=ha;
        b>>=1;
    }
    return r;
}

void dfs(int u,int f){
    siz[u]=l_hs[u]=1;
    fa[u]=f;
    sum_hson[u]=0;
    for(int v:t[u]){
        if(v==f)continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
    int mx=0;
    for(int v:t[u]){
        if(v==f)continue;
        sum_hson[u]+=l_hs[v];
        //bug(u)bug(v)bugln(l_hs[v])
        if(mx<siz[v]){
            mx=siz[v];
            h_son[u]=v;
            l_hs[u]=1+l_hs[v];
        }
    }

}

void solve(){
    scanf("%lld",&n);
    For(i,1,n)t[i].clear();
    For(i,2,n){
        int u,v;
        scanf("%lld%lld",&u,&v);
        t[u].eb(v);
        t[v].eb(u);
    }
    ans=0;
    dfs(1,0);
    /*
    For(i,1,n){
        bug(i)bug(h_son[i])bug(l_hs[i])bugln(sum_son[i])
    }buggln
    */
    //bugln(8*ksm(3,ha-2)%ha)
    For(u,1,n){
        for(int v:t[u]){
            if(v==fa[u])continue;
            //bug(u)bug(v)bug(siz[v])bug(sum_hson[u])bug(l_hs[v])buggln
            (ans+=siz[v]*(sum_hson[u]-l_hs[v])%ha*ksm(sum_hson[u],ha-2)%ha)%=ha;
            //bugln(ans)
        }
    }

    //bug(57*ksm(10,ha-2)%ha)
    printf("%lld\n",ans);
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&c,&T);
    /*
    For(i,1,1000){
        For(j,1,100){
            if(i*ksm(j,ha-2)%ha==549034400){
                printf("%lld %lld\n",i,j);
            }
        }
    }
    */
    while(T--){
        solve();
    }
    return 0;
}
/*
c6&7

Oh no! AFO!!!!!!!
I think I will just get 8+15+12... (11:57)

12:08
Boring. Because I cannot solve the problems or get any scores anymore...

WHY AM I DOING THIS?

The problems are too difficult!!!!!!!!!!!!!!!
I cannot understand the description of the problem (Do I spell "description" correctly?)
I cannot get the correct answer the second case in output#1 by myself,I just know it's 117/20,but why do I think it should be 57/10??????

12:22
bu xiang xie ying yu le,yin wei ying yu tai cha le.
fa xian zai Code::Blocks zhong ru guo yong shu biao zhi zhen xuan ting zai dan ci shang, hui chu xian jie shi.
wei shen me wo suan chu lai di yi ge yang li de di er zu shu ju da an shi 57/10, dan shi yang li shu chu shi 117/20?????

hui yi yi xia guo qu xue xi xin xi xue ao sai de jing li:

5 nian ji kai shi xue xi xin ao
dan shi mei shen me jin zhan
zhi hou huan le yi jia ji gou, zhe cai you le ji xu de jin bu

7 nian ji,di yi ci can jia CSP-J,but dang shi hai shen me dou bu hui
zhi na le 145

8 nian ji you yu xi jie mei zhu yi dao wei,
dao zhi T3 zha diao le ,yuan lai ke yi 100,dan shi zui hou 0
yin wei int han shu mei xie return
zui hou 140 yi han shou chang

9 nian ji mao si ti mu jian dan,chu le T4 qi ta dou dui,de fen 315
tong shi di yi ci can jia CSP-S
dang shi hai shen me dou bu hui,sui bian xie le ge 130

xian zai gao 1,
CSP-S na le ~192,kao de bu ru yi qi xun lian de tong xue,jue de NOIP yi deng mei shen me xi wang.
dan shi yun qi ke neng bi jiao hao,T3 yong le cuo wu de tan xin na dao le 24 fen.
100+28+24+5=157 de dao yi deng
xiang zhe ming nian ke neng mei shen me ji hui zai ci na dao yi deng ,
yu shi xiang zhe lai sheng xuan ti yan yi fan
26.3.4 wan shang wo zui hou yi ci qu ji fang xun lian,kan le kan qian liang nian de zhen ti
jue de bu fen fen hai shi neng gou na dao de
but wei shen me jin nian de ti mu bu fen fen zhe me nan da?
ye xu shi wo de shi li hai bu gou ba...
bi jing zhun kao zheng hao dou yi jing pai dao le 79 hao
zhi shi lai ti yan yi xia, bu shi lai zhen zheng de chong sheng dui.

12:40 Go To WC.
12:43 Back

Never notice me,
never call my name with your voice!

13:10
ma shang jiu yao jie shu le,ba gai shan de dong xi shan diao,zui hou zai ce shi yi bian
chui si zheng zha dan shi wu guo
fang qi le
TAT  (>_<)  QwQ
13:15
ju li kao shi jie shu hai you 15 fen zhong


AFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFO
AFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFO
AFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFOAFO

*/
