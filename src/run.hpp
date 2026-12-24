#pragma once
#include "combat.hpp"
#include <random>
namespace kh {
enum class Phase { Idle, Play, Offer, Victory, Endless, Over };
enum class Gear { Crystal, Clock, Star };
inline constexpr const char* gearName[]={"Crystal","Clock","Star"};
struct Meta {
    int bank{}, record{}, unlocked=1, gear=0;
    int rank()const{return std::min(bank/100,30);}
    void cycle(){
        do {gear=(gear+1)%3;} while(!(unlocked&(1<<gear)));
    }
    void reward(int kills,int score,int elites){
        bank=std::min(10000000,bank+std::min(kills,100000)+10*std::min(elites,1000));
        record=std::max(record,score);
        if(elites>=1) unlocked|=2;
        if(elites>=3) unlocked|=4;
    }
};
inline constexpr int perks=spells+3;
inline const char* perk(int idx){
    if(idx<spells) return book[idx].name;
    return idx==spells?"Reach":idx==spells+1?"Haste":"Insight";
}
struct Offer {int id=-1,quality=1;};
struct Spawn {int object; bool elite; float scale;};
struct Run {
    std::mt19937 rng{1};
    Phase phase=Phase::Idle;
    bool endless=false;
    int duration=1200000,elapsed=0,level=1,xp=0,kills=0,score=0,elites=0;
    int nextElite=300000,spawnWait=0,created=0,rerolls=3,banishes=2;
    int rank[perks]{},cool[spells]{},hits[spells]{},damage[spells]{};
    bool blocked[perks]{};
    int cursor=0,metaRank=0,gear=0;
    Offer choices[3]{};
    Cast casts[spells]{};
    bool running() const{return phase==Phase::Play||phase==Phase::Offer||phase==Phase::Endless;}
    int need() const{return 30+10*(level-1);}
    int minutesOver() const{return std::max(0,elapsed-duration)/60000;}
    int pressure() const{return elapsed/60000;}
    int cap(int ceiling)const{return std::min(ceiling,4+pressure());}
    void begin(u32 seed,int minutes,const Meta& meta){
        *this=Run{};
        rng.seed(seed);duration=std::clamp(minutes,1,20)*60000;
        nextElite=std::min(300000,duration);
        phase=Phase::Play;rank[0]=1;metaRank=meta.rank();gear=meta.gear;
        if(gear==int(Gear::Crystal)) rank[spells]=1;
        if(gear==int(Gear::Clock)) rank[spells+1]=1;
        if(gear==int(Gear::Star)) rank[spells+2]=1;
    }
    bool roll(){
        int pool[perks],n=0;
        for(int i=0;i<perks;++i) if(!blocked[i]&&rank[i]<8) pool[n++]=i;
        if(!n) return false;
        std::shuffle(pool,pool+n,rng);cursor=0;
        for(int i=0;i<3;i++){
            int r=int(rng()%100);
            choices[i]=i<n?Offer{pool[i],r<5?3:r<25?2:1}:Offer{};
        }
        phase=Phase::Offer;return true;
    }
    void levelup(){
        if(phase==Phase::Offer||xp<need()) return;
        xp-=need();++level;roll();
    }
    void choose(){
        if(phase!=Phase::Offer) return;
        auto o=choices[cursor];if(o.id<0) return;
        rank[o.id]=std::min(8,rank[o.id]+o.quality);
        phase=endless?Phase::Endless:Phase::Play;levelup();
    }
    void reroll(){if(phase==Phase::Offer&&rerolls>0){--rerolls;roll();}}
    void banish(){
        if(phase!=Phase::Offer||!banishes) return;
        int i=choices[cursor].id;
        if(i<0) return;
        blocked[i]=true;
        if(roll()) --banishes;else blocked[i]=false;
    }
    void credit(bool boss){
        if(!running()) return;
        ++kills;if(boss) ++elites;
        score=std::min(1000000000,score+(boss?1000:10)*(1+pressure()/5));
        xp+=(boss?50:10)*(100+rank[spells+2]*10+metaRank)/100;
        levelup();
    }
    void advance(int dt){
        if(phase!=Phase::Play&&phase!=Phase::Endless) return;
        elapsed=std::min(86400000,elapsed+dt);
        spawnWait=std::max(0,spawnWait-dt);
        if(!endless&&elapsed>=duration) phase=Phase::Victory;
    }
    void extend(){
        if(phase==Phase::Victory){phase=Phase::Endless;endless=true;}
    }
    Spawn pending()const{
        const bool elite=elapsed>=nextElite;
        const int type=elite?303:(created%5==4&&pressure()>=3?120:(created%2?301:302));
        return {type,elite,(elite?3.f:1.f)*(1.f+0.05f*std::min(20,pressure())+0.10f*std::min(50,minutesOver()))};
    }
    void accepted(bool elite){
        ++created;spawnWait=std::max(650,1700-50*pressure());
        if(elite) nextElite+=300000;
    }
    template<class Hit> void attack(const Scene& scene,int dt,Hit hit){
        if(phase!=Phase::Play&&phase!=Phase::Endless) return;
        for(int i=0;i<spells;++i){
            if(!rank[i]) continue;
            cool[i]=std::max(0,cool[i]-dt);
            if(!cool[i]&&!casts[i].active()&&casts[i].begin(scene,i,rank[i]-1,1+0.1f*rank[spells]))
                cool[i]=book[i].cooldown*(100-4*rank[spells+1]-3*(rank[i]-1))/100;
            hits[i]+=casts[i].tick(scene,dt,[&](const Actor& e,int id){return hit(e,id,i);});
        }
    }
};
}
