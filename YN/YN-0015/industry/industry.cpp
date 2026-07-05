/*
[0,0]
author@fkxr(lg uid=995934)

hai ke tan yin zhou 
yan tao wei mang xin nan qiu
yue ren yu tian mu
yun xia ming mie huo ke du 
tian mu lian tiang xiang tian heng
shi ba wu yue yan chi chen
tian tai si wan ba qian zhang 
dui ci yu dao dong nan qing

wo yu yin zhi meng wu yue 
yi ye fei du jing hu yue
hu yue zhao wo ying
song wo zhi shan xi 
xie gong su chu jin shang zai 
lv shui dang yang qin yuan ti 
jiao zhu xie gong ji
sheng deng qin yun ti
ban bi jian hai ri 
kong zhong wen tian ji
qian yan wan zhuan lu bu ding 
mi hua yi shi hu yi ming
*/
#include<bits/stdc++.h>
using namespace std;
vector<int>e[15];
vector<int>a[15][15];
int rt;
vector<int> dfs(int x,int fa){
    for(auto i:e[x])if(i!=fa){
        auto res=dfs(i,x);
        for(auto i:res)
            a[rt][x].push_back(i);
    }sort(a[rt][x].begin(),a[rt][x].end());
    return a[rt][x];
}
/*
dui jiu dang ge ren sheng ji he
pi ru zhao lu qu ri ku duo
kai dang yi kang you si nan wang
he yi jie you wei you du kang
qin qin zi jin you you wo xin
dan wei jun gu cheng ying zhi jin
you you lu ming shi ye zhi ping 
wo you jia bin gu se chui sheng
yue ming xing xi wu que nan fei 
rao shu san za he zhi ke yi
yue mo du qian wang yong xiang cun
*/
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int Tid;cin>>Tid;
    int n;cin>>n;
    for(int i=1;i<n;i++){
        int x,y;cin>>x>>y;
        e[x].push_back(y);
        e[y].push_back(x);
    }for(int rt=1;rt<=n;rt++){
        dfs(rt,rt);
    }int q;cin>>q;
    for(;q--;){
        int x,y;cin>>x>>y;
        int r;cin>>r>>r>>r;
        int cnt=1;
        for(int rt=1;rt<=n;rt++){
            cnt+=(a[rt][x]>a[rt][y]);
        }
        cout<<cnt<<"\n";
    }
    return 0;
}
/*
xun yang jiang tou ye song ke
feng ye di hua qiu se se 
zhu ren xia ma ke zai chuan 
ju jiu yu ying wu guan xian
zui bu cheng huan can jiang bie 
bie shi mang mang jiang jin yue

hu wen shui shang pi pa sheng 
zhu ren wang gui ke bu fa
xun sheng an wen tan zhe shei
pi pa sheng ting yu yu chi 
yi chuan xiang jin yao xiang jian
tian jiu hui deng chong kai yan
qian hu wan huan shi chu lai 
you bao pi pa ban zhe mian
zhuan zhou bo xian san liang sheng
wei cheng qu diao xian you qing
xian xian yan yi sheng sheng si 
si su ping sheng bu de zhi
di mei xing shou xu xu tan 
shuo jin xin zhong wu xian shi
qin long man nian mo fu tiao
chu wei ni chang hou liu yao 
da xian cao cao ru ji yu
xiao xian qie qie ru si yu
cao cao qie qie cuo za tan
da zhu xiao zhu luo yu pan
yin ping zha po shui jiang beng
tie ji tu chu dao qiang ning
jian guan ying yu hua di hua 
you yan quan liu bing xia nan
bing quan leng se xian ning jue
ning jue bu tong sheng zan xie
qu zhong shou bo dang xin hua 
si xian yi sheng ru lie bo
dong chuan xi fang qiao wu yan
wei jian jiang xin qiu yue bai
*/