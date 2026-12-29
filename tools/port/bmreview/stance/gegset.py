"""gegset.py: the forms to choose for the enemies (map models no reviewed unit uses) -> t/geg_all.txt, t/geg.json
(id -> key, zu, name, class, weapon, number of placed units, preselection of standing / running / attack and from whom)"""
import json,collections
SH=json.load(open("t/share2.json")); G=json.load(open("t/geg_key.json"))
U={l.split("=")[0]:l.split("=",1)[1].split(":")[0] for l in open("build_mod/battle-models/motions/units.txt") if "=" in l and l[0]!="#"}
# key, person, job, item, name, weapon, rate of the battle run (0: none), group
T='''soldier2_f NEPHENEE HALBERDIER_F IRONLANCE Nephenee Halberdier Lanze 1.5
soldier3_f NEPHENEE HOLYLANCER_F IRONLANCE Nephenee Sentinel Lanze 1.5
soldier1 BEGNIONSOLDIER SOLDIER IRONLANCE Soldat Soldier Lanze 1.5
soldier2 BEGNIONSOLDIER2 HALBERDIER IRONLANCE Soldat Halberdier Lanze 1.5
sworder1 BEGNIONBLADE BLADE IRONSWORD Schwertkämpfer Myrmidon Schwert 1.5
sworder2 BEGNIONBLADE2 SWORDMASTER IRONSWORD Schwertkämpfer Swordmaster Schwert 1.3
fighter1 BEGNIONFIGHTER FIGHTER IRONAXE Axtkämpfer Fighter Axt 1.5
fighter2 BEGNIONFIGHTER2 WARRIOR IRONAXE Axtkämpfer Warrior Axt 1.5
barbarian GOON BANDIT IRONAXE Bandit Bandit Axt 1.5
archer1 BEGNIONARCHER ARCHER IRONBOW Bogenschütze Archer Bogen 0
archer2 BEGNIONARCHER2 SNIPER IRONBOW Bogenschütze Sniper Bogen 0
thief1 GOON_THIEF THIEF IRONKNIFE Dieb Thief Dolch 1.3
thief2 GOON_ROGUE ROGUE IRONKNIFE Dieb Rogue Dolch 1.3
armor1 BEGNIONLARMOR LANCEARMOR IRONLANCE Ritter Lance_Armor Lanze 2.5
armor_2_ta BEGNIONLARMOR2 GLORYDUX IRONLANCE Ritter Lance_General Lanze 3
zelgius ZELGIUS MARSHAL_Z IRONSWORD Zelgius General Schwert 3
knight1_sw BEGNIONSKNIGHT SWORDKNIGHT IRONSWORD Reiter Sword_Knight Schwert 1.3
knight1_sp BEGNIONLKNIGHT LANCEKNIGHT IRONLANCE Reiter Lance_Knight Lanze 1.3
knight1_ax BEGNIONAKNIGHT AXEKNIGHT IRONAXE Reiter Axe_Knight Axt 1.3
knight1_bw BEGNIONBKNIGHT BOWKNIGHT IRONBOW Reiter Bow_Knight Bogen 0
knight2_sw BEGNIONSKNIGHT2 BLADEKNIGHT IRONSWORD Reiter Blade_Paladin Schwert 1.3
knight2_sp BEGNIONLKNIGHT2 GLORYKNIGHT IRONLANCE Reiter Lance_Paladin Lanze 1.3
knight2_ax BEGNIONAKNIGHT2 GREATKNIGHT IRONAXE Reiter Axe_Paladin Axt 1.3
knight2_bw BEGNIONBKNIGHT2 ARROWKNIGHT IRONBOW Reiter Bow_Paladin Bogen 0
p_knight1 BEGNIONPKNIGHT PEGASUSKNIGHT IRONLANCE Pegasusritter Pegasus_Knight Lanze 1
p_knight2 BEGNIONPKNIGHT2 FALCONKNIGHT IRONLANCE Pegasusritter Falcon_Knight Lanze 1
d_knight1 BEGNIONDKNIGHT DRAGONKNIGHT IRONAXE Drachenritter Dracoknight Axt 1
d_knight2 BEGNIONDKNIGHT2 DRAGONMASTER IRONAXE Drachenritter Dragonmaster Axt 1
mage1_f BEGNIONFMAGE FIREMAGE FIRE Magier Fire_Mage Feuerzauber 0
mage1_t BEGNIONTMAGE THUNDERMAGE THUNDER Magier Thunder_Mage Donnerzauber 0
mage1_w BEGNIONWMAGE WINDMAGE WIND Magier Wind_Mage Windzauber 0
mage2_f BEGNIONFMAGE2 FIRESAGE FIRE Magier Fire_Sage Feuerzauber 0
mage2_t BEGNIONTMAGE2 THUNDERSAGE THUNDER Magier Thunder_Sage Donnerzauber 0
mage2_w DAYNEWMAGE2 WINDSAGE WIND Magier Wind_Sage Windzauber 0
druid BEGNIONDRUID DRUID WORM Dunkelmagier Druid Dunkelzauber 0
priest1 BEGNIONPRIEST PRIEST LIVE Priester Priest Stab 1.5
priest2 DAYNEPRIEST2 BISHOP LIGHT Priester Bishop Lichtzauber 1.5
priest3_h HETZEL SAINT LIGHT Hetzel Saint Lichtzauber 1.5
priest3_l LEKAIN SAINT_SP LIGHT Lekain Saint Lichtzauber 0
cat GALIA_CAT BEASTTRIBE_C - Katze Menschengestalt - 0
bea_ca GALIA_CAT CAT - Katze verwandelt - 0
tiger GALIA_TIGER BEASTTRIBE_T - Tiger Menschengestalt - 0
bea_ti GALIA_TIGER TIGER - Tiger verwandelt - 0
bird_c KILVAS BIRDTRIBE_C - Rabe Menschengestalt - 0
bird_cr KILVAS CROW - Rabe verwandelt - 0
bird_h PHOENICIS BIRDTRIBE_H - Falke Menschengestalt - 0
bird_ha PHOENICIS HAWK - Falke verwandelt - 0
dra_r GOLDOA_RED DRAGONTRIBE_R - Roter_Drache Menschengestalt - 0
dragon_r GOLDOA_RED REDDRAGON - Roter_Drache verwandelt - 0
dra_w GOLDOA_WHITE DRAGONTRIBE_W - Weißer_Drache Menschengestalt - 0
dragon_w GOLDOA_WHITE WHITEDRAGON - Weißer_Drache verwandelt - 0
degin DHEGINHANSEA DRAGONKING - Dheginsea Menschengestalt - 0
dragon_d DHEGINHANSEA BLACKDRAGON - Dheginsea verwandelt - 0'''
N=dict(EDDIE="Edward",LEONARDO="Leonardo",LOFA="Rolf",CHINON="Shinon",MEG="Meg",TAURONEO="Tauroneo",CHAP="Brom",GATRIE="Gatrie",RETHE="Lethe",LAY="Ranulf",LIRE="Lyre",MORDY="Mordecai",KISA="Kyza",MWARIM="Muarim",JANAFF="Janaff",VULCI="Ulki",NEALUCHI="Nealuchi",NAESALA="Naesala",TIBARN="Tibarn",VIZE="Vika",JILL="Jill",HAAR="Haar",KURTHNAGA="Kurthnaga",ENA="Ena",NASIR="Nasir",GORT="Gareth",NOYCE="Nolan",BOLE="Boyd",GEOFFRAY="Geoffrey",OSCAR="Oscar",FRIEDA="Fiona",MAKAROV="Makalov",KEVIN="Kieran",TIAMAT="Titania",PELLEAS="Pelleas",TOPUCK="Tormod",ERINCIA="Elincia",MARCIA="Marcia",TANIS="Tanith",SIGRUN="Sigrun",KILROY="Rhys",OLIVER="Oliver",ERLAN="Bastian",BRAD="Aran",WUHALADA="Danved",ZIHARK="Zihark",SOANEVALCKE="Stefan",SOTHE="Sothe",DARKKNIGHT="Schwarzer Ritter")
def pick(k,a):
    l=SH[k][a]; v=[]
    for who,c in l:
        if a=="att": x={"kampf":"kampf","karte":"karte"}.get(c)
        else:
            d=c[{"pois":0,"move":2}[a]]; d=c[1] if d=="0" else d
            x="kampf" if d=="3" else "karte"
        if x: v.append((x,N[who]))
    if not v: return None
    w=collections.Counter(x for x,_ in v).most_common()
    if len(w)>1 and w[0][1]==w[1][1]: return None
    return [w[0][0],sorted({n for x,n in v if x==w[0][0]}),sorted({n for x,n in v if x!=w[0][0]})]
O={}
for i,l in enumerate(T.split("\n")):
    k,p,j,it,n,c,w,r=l.split(); v="v%d"%(200+i)
    O[v]={"key":k,"zu":U[k],"pid":"PID_"+p,"jid":"JID_"+j,"item":it,"n":n.replace("_"," "),"c":c.replace("_"," "),"w":w,"rate":float(r),
      "att":not(c=="Menschengestalt" or k=="priest1"),"cnt":sum(g["n"] for g in G if g["key"]==k),"pre":{"s":pick(k,"pois"),"r":pick(k,"move") if float(r) else None,"a":pick(k,"att") if c!="Menschengestalt" else None}}
json.dump(O,open("t/geg.json","w"),ensure_ascii=False,indent=1)
open("t/geg_all.txt","w").write("".join("%s %s %s %s\n"%(v,o["pid"],o["jid"],o["item"]) for v,o in O.items()))
if __name__=="__main__":
    for v,o in O.items(): print(v,o["key"],o["n"],o["c"],o["cnt"],{a:x and (x[0],x[1],x[2]) for a,x in o["pre"].items()})
