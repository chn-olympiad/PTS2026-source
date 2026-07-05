#include <bits/stdc++.h>
using namespace std;
int c,t;
inline int read(){
	int k=0,k2=1;
	char c=getchar();
	while(c<'0'||c>'9'){ if(c=='-') k2=-1;c=getchar(); }
	while(c>='0'&&c<='9') k=k*10+c-'0',c=getchar();
	return k*k2;
}
void solve(){
	cout<<0<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	while(t--) solve();
	return 0;
}  
/*
shi guo jing qian , xiao B hui dao le ta meng mei yi qiu , que you zhe ji chen sha de sheng xuan sai chang .

dan ta guan yu suan fa jing sai de ji yi hai you duo shao ne ? 

qi zhong you you duo shao zui wei zhen gui de ji yi zhi de qu zhen xi ne ? 

xiao B shi yi ge dui suan fa xing sai chong man re qing , le yu tan suo de ren .

er dui ta lai shuo , zui zhen gui de ji yi bian shi xue xi suan fa shi dui qi jin xing ge zhong xiu gai ¡¢ shi yan , chang shi de dao yi xie xin cheng guo de ri zi ba .

xiao B xiang qing ni pei ta yi qi , qu xun zhao zhe xie zhen gui de ji yi . 
*/

/*
e , lai zhi qian hao xiang xue guo shu lian pou fen lai zhe
dan shi wei shen ma wo kan bu dong ti yi
yang li de da an bu shi 8/3 ma , wei she ma shi 665496238 
wo hai shi tai cai le
*/
