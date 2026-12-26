// C11 core. All currency in cents, quantity and time in hundredths.
// Index -1 selects the draft. The UI serializes reports through the same API.
enum { ITEMS=6, FIELDS=8, LIMIT=1000 };
typedef long long Money;
typedef struct {int qty,price,material;} Item;
static const Item bid[ITEMS]={{642,4950,2000},{113,6580,3000},{12,780000,350000},
 {6,720000,320000},{11200,4900,1800},{133,125000,50000}};
static const int rate[FIELDS]={0,0,3000,2000,8000,6000,7000,5000};
typedef struct {int selected,values[FIELDS];} Line;
typedef struct {int date,unread;Line lines[ITEMS];} Report;
static Report saved[LIMIT],draft;
static int count;
static int valid(int i){return i>=0&&i<ITEMS;}
static Report *get(int i){return i==-1?&draft:i>=0&&i<count?&saved[i]:0;}
int unitRate(int i,int f){
 if(!valid(i)||f<0||f>=FIELDS)return 0;
 return f==0?bid[i].price:f==1?bid[i].material:rate[f];
}
int contract(int i){return valid(i)?bid[i].qty:0;}
void clearDraft(void){draft=(Report){0};}
void resetLedger(void){count=0;clearDraft();}
void selectLine(int i,int on){if(valid(i))draft.lines[i]=(Line){.selected=!!on};}
int setValue(int i,int f,int v){
 if(!valid(i)||f<0||f>=FIELDS||v<0||v>99999999)return 0;
 draft.lines[i].values[f]=v;return 1;
}
int selected(int r,int i){Report *p=get(r);return p&&valid(i)&&p->lines[i].selected;}
int value(int r,int i,int f){return selected(r,i)&&f>=0&&f<FIELDS?get(r)->lines[i].values[f]:0;}
int validate(int date){
 if(date<=0)return 1;
 if(count==LIMIT)return 2;
 for(int j=0;j<count;j++)if(saved[j].date==date)return 3;
 int n=0;
 for(int i=0;i<ITEMS;i++)if(selected(-1,i)){
  int q=value(-1,i,0);n++;
  if(q<=0)return 10+i;
  if((i==2||i==3||i==5)&&q%100)return 20+i;
 }
 return n?0:4;
}
int submit(int date){
 int err=validate(date);if(err)return err;
 draft.date=date;draft.unread=3;saved[count++]=draft;clearDraft();return 0;
}
void readAlert(int r,int bits){if(r>=0&&r<count)saved[r].unread&=~bits;}
int unread(int r){return r>=0&&r<count?saved[r].unread:0;}
int alertCount(void){int n=0;for(int r=0;r<count;r++)n+=(unread(r)&1)+(unread(r)>>1);return n;}
static Money cost(int r,int i,int f){return ((Money)value(r,i,f)*unitRate(i,f)+50)/100;}
double component(int r,int i,int f){return (double)cost(r,i,f);}
// Metrics 0..8: quantity, earned, labor, equipment, materials, total,
// contribution, margin %, completion %. -2 means all submitted reports.
double metric(int r,int item,int m){
 Money qty=0,earned=0,labor=0,equip=0,material=0,totalBid=0;
 for(int i=0;i<ITEMS;i++){
  if(item!=-1&&item!=i)continue;
  totalBid+=(Money)bid[i].qty*bid[i].price;
  for(int j=r==-2?0:r;j<(r==-2?count:r+1);j++){
   if(!selected(j,i))continue;
   qty+=value(j,i,0);earned+=cost(j,i,0);material+=cost(j,i,1);
   labor+=cost(j,i,2)+cost(j,i,3);
   for(int f=4;f<8;f++)equip+=cost(j,i,f);
  }
 }
 Money total=labor+equip+material,profit=earned-total;
 switch(m){
 case 0:return qty/100.0;case 1:return earned;case 2:return labor;case 3:return equip;
 case 4:return material;case 5:return total;case 6:return profit;
 case 7:return earned?100.0*profit/earned:0;
 case 8:return totalBid?100.0*earned/totalBid:0;
 default:return totalBid;
 }
}
