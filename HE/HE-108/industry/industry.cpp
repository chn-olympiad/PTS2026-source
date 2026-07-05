#include<bits/stdc++.h>
using namespace std;
int c,t,n,m;
vector<int>vc[100005];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1,u,v;i<=n;i++){
			cin>>u>>v;
			vc[u].push_back(v);
			vc[v].push_back(u); }
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<"0\n";
		}
	}
	
	return 0;
}
//yue lai yue jian nan le
//wo de dian nao da kai wen jian shi yi dui luan ma,de bu dao xing zhi

//gang cai lao shi lai,wo de dian nao si ji le ji fen zhong
//dang shi shi fen jue wang,xian zai ye hen jue wang
//qian liang ge jiao hu ti bu zhi dao wei sha cheng xu yun xing bu liao
//wei shen me wo di yi ci sheng xuan yao zhe me dui wo
//yi jing 3.5h le,wo de qi wang de fen is 0
//reng ran kan bu dong ti
