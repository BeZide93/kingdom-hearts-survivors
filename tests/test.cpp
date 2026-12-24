#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/run.hpp"
#include <cassert>
#include <iostream>
using namespace kh;
int main(){
    Meta meta;
    meta.cycle();assert(meta.gear==0);
    Run r;
    r.begin(93,20,meta);
    assert(r.cap(8)==4&&r.pending().object==302);
    r.accepted(false);
    assert(r.pending().object==301&&r.spawnWait>0);
    for(int n=0;n<3;++n) r.credit(false);
    assert(r.phase==Phase::Offer&&r.level==2&&r.xp==0);
    assert(r.choices[0].id!=r.choices[1].id&&r.choices[0].id!=r.choices[2].id);
    r.advance(500);
    assert(r.elapsed==0);
    int removed=r.choices[0].id;
    r.banish();assert(r.blocked[removed]&&r.banishes==1);
    for(int i=0;i<5;i++){
        r.reroll();
        for(auto c:r.choices) assert(c.id!=removed);
    }
    assert(r.rerolls==0);
    int perkId=r.choices[0].id;
    int before=r.rank[perkId];
    r.choose();assert(r.rank[perkId]>before);
    r.advance(300000);
    assert(r.pending().elite&&r.pending().object==303&&r.cap(8)==8);
    r.accepted(true);
    assert(!r.pending().elite);
    r.credit(true);assert(r.elites==1);
    while(r.phase==Phase::Offer) r.choose();
    r.advance(900000);
    assert(r.phase==Phase::Victory);
    r.extend();r.advance(60000);
    assert(r.endless&&r.minutesOver()==1&&r.phase==Phase::Endless);
    meta.reward(100,3000,3);meta.cycle();
    assert(meta.rank()==1&&meta.record==3000&&meta.gear==1);
    meta.cycle();assert(meta.gear==2);
    r.begin(17,20,meta);
    assert(!r.kills&&!r.score&&!r.endless&&r.rank[spells+2]==1);
    Scene s{};s.count=3;
    for(int i=0;i<3;i++){s.foes[i].hp=30;s.foes[i].handle=u32(i+1);}
    int requests=0;
    for(int i=0;i<spells;++i) r.rank[i]=1;
    for(int i=0;i<12000;++i){
        r.advance(100);
        r.attack(s,100,[&](auto&,int,int){++requests;return true;});
    }
    assert(r.phase==Phase::Victory);
    for(int n:r.hits) assert(n>0);
    std::cout<<"20 min, simulated strike calls "<<requests<<'\n';
    for(int i=0;i<1000;++i){
        r.begin(i,5,meta);
        for(int j=0;j<90;++j){
            r.credit(j%4==0);
            if(r.phase==Phase::Offer){
                if(j%3==0) r.banish();
                r.choose();
            }
        }
        for(auto n:r.rank) assert(n>=0&&n<=8);
    }
}
