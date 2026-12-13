                                                //Copyright (C) 2022 - Gabriele Fiorino.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>                                
//#include <stdint.h>

int cifrareodecifrare();
void inseriscimessaggio();
void permutazioneiniziale();

void permutazioneiniziale_cbc();

int covertiinbitmessaggio();

void sinistra_e_destra_messaggio();
void espanzione_permutazione(int f);

void inseriscichiave();
void convertiinbitchiave();
void permuted_Choice_1();

void sinistra_e_destra_chiave();


void shiftPos(int f);
void shiftPos2(int f);
void permuted_Choice_2();

void operazioneXOR();

void s_box();
void s_box_2();
void s_box_3();
void s_box_4();
void s_box_5();
void s_box_6();
void s_box_7();
void s_box_8();

void permutazione();

void XOR_sinistra_e_destra_testo();


void nuovadestra();
void nuovasinistra();

void nuovasinistrachiave();
void nuovadestrachiave();

void bit_swap();
void permutazioneiniziale_inversa(int c);

int inseriscimessaggio_d();
void permutazioneiniziale_d(int b, int g);

void schift_d0(int f);
void shiftPos_d(int f);
void shiftPos2_d(int f);

void da_binario_a_lettera();



void Chiper_Block_Chaining_IV(int b, int g);
void Chiper_Block_Chaining_IV_decifratura(int b, int g);

void Chiper_Block_Chaining(int b); 

void inserisci_vettore_iniziale();

void coverti_in_bit_vettore();
void stampablocchi(int c);

void xor_testo_cifrato_iniziale_testo_decifrato_successivo(int s);
void da_binario_a_lettera_decifratura(int s);

void stampablocchi_decifratura(int c);

void leggi_parola(const char* nome, char* dest, int maxlen, int lunghezza_esatta);
int esegui_operazione(int risp);
void libera_memoria();
void salva_testo_cifrato(int nblocchi);
void stampa_messaggio_decifrato(int nblocchi);



int s_box1[4][16] = {  {14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7},
		       {0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8},
		       {4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0},
		       {15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13}};

int s_box2[4][16] = {  {15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10},
		       {3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5},
		       {0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15},
		       {13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9}};

int s_box3[4][16] = {  {10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8},
		       {13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1},
		       {13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7},
		       {1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12}};

int s_box4[4][16] = {  {7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15},
		       {13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9},
		       {10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4},
		       {3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14}};

int s_box5[4][16] = {  {2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9},
		       {14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6},
		       {4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14},
		       {11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3}};

int s_box6[4][16] = {  {12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11},
		       {10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8},
		       {9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6},
		       {4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13}};

int s_box7[4][16] = {  {4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1},
		       {13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6},
		       {1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2},
		       {6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12}};

int s_box8[4][16] = {  {13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7},
		       {1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2},
		       {7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8},
		       {2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11}};

char* chiave;

char* messaggio; 
int** convertibinary;
int* binary;
int* newbinary;

int* sinistramessaggio;
int* destramessaggio;
int* destramessaggio_con_espanzione;

int** Kconvertibinary;
int* Kbinary;
int* Knewbinary;

int* sinistrachiave;
int* destrachiave; 
int* shiftdestrachiave;  //sara la sinistra nella fase 2 
int* shiftsinistrachiave;

int*  chiaveinChoice2;  //chiave riunita prima della Choice 2 = 56
int*  chiaveinChoice2_permutata;  // = 48

int* testo_xor_chiave;
int* testo_in_box;
int* permutazioneP;
int* xor_sinistra_destra_messaggio;
int* bitswap;
int* permutazioneinversa;
char* messaggio_d;

int* bit;
char* vettore;

int* testo_xor_IV;
int** vettoreinbinary;

int* vettorebinary;

int* testo_xor_testo_successivo;

int* testo_cifrato;

int* testo_decifrato_blocchi;

/*       int vettore [lunghezzamessaggio];
	int count = 0;
	char c = 'A';
	for(int i = 0; i<8; i++){
		if(c | (1 << i)){
			vettore[count] = 1;	//se è 1	
		}else{
			vettore[count] = 0;//se è 0
		}
		count++;
	}
	char c1 = 56;
	char c2 = 36;
	
	char xor = c1 ^ c2 ;
	
	uint64_t var1 = 57987;
	uint64_t var2 = 57987;
	uint64_t var3 = var1 ^ var2;          #include <stdint.h>
*/



int esegui_operazione(int risp){

 libera_memoria();  //libera i buffer grandi dell'operazione precedente


 int contatore = 0;
 int g = 0;   //conta quante volte ci sta il 64 nel numero complessivo di bit del messaggio
 
 
 vettore   = (char*)(malloc(sizeof(char)*1000));

 chiave    = (char*)(malloc(sizeof(char)*100));
 messaggio = (char*)(malloc(sizeof(char)*1000000)); 
 
 
 convertibinary  = (int**)(malloc(sizeof(int*) *26));
 for(int i = 0; i < 26; i++) { *(convertibinary + i) = (int*)malloc(sizeof(int) *8);  }
  
 Kconvertibinary = (int**)(malloc(sizeof(int*) *26)); 
 for(int i = 0; i < 26; i++){ *(Kconvertibinary + i) = (int*)malloc(sizeof(int) *8); }
 
 vettoreinbinary = (int**)(malloc(sizeof(int*) *26)); 
 for(int i = 0; i < 26; i++){ *(vettoreinbinary + i) = (int*)malloc(sizeof(int) *8); }
 
 vettorebinary                  = (int*)(malloc(sizeof(int*) *100));
 binary                         = (int*)(malloc(sizeof(int*) *64000000)); //1.000.000 di blocchi 
 Kbinary                        = (int*)(malloc(sizeof(int*) *100));
 newbinary                      = (int*)(malloc(sizeof(int*) *100));
 Knewbinary                     = (int*)(malloc(sizeof(int*) *100));
 sinistramessaggio              = (int*)(malloc(sizeof(int*) *32));
 destramessaggio                = (int*)(malloc(sizeof(int*) *32));
 destramessaggio_con_espanzione = (int*)(malloc(sizeof(int*) *48));
 sinistrachiave                 = (int*)(malloc(sizeof(int*) *28));
 destrachiave                   = (int*)(malloc(sizeof(int*) *28));
 shiftdestrachiave              = (int*)(malloc(sizeof(int*) *28));
 shiftsinistrachiave            = (int*)(malloc(sizeof(int*) *28));
 chiaveinChoice2                = (int*)(malloc(sizeof(int*) *56)); //chiave riunita prima della Choice 2 -56
 chiaveinChoice2_permutata      = (int*)(malloc(sizeof(int*) *48));
 testo_xor_chiave               = (int*)(malloc(sizeof(int*) *48));
 testo_in_box                   = (int*)(malloc(sizeof(int*) *32));
 permutazioneP                  = (int*)(malloc(sizeof(int*) *32));
 xor_sinistra_destra_messaggio  = (int*)(malloc(sizeof(int*) *32));
 bitswap                        = (int*)(malloc(sizeof(int*) *64));
 permutazioneinversa            = (int*)(malloc(sizeof(int*) *64));
 testo_xor_IV                   = (int*)(malloc(sizeof(int*) *64000000));// 1.000.000 di blocchi 
 testo_decifrato_blocchi        = (int*)(malloc(sizeof(int*) *64000000)); 
 messaggio_d                    = (char*)(malloc(sizeof(char)*64000000)); // 1.000.000 di lettere
 testo_xor_testo_successivo     = (int*)(malloc(sizeof(int*) *64));
 testo_cifrato                  = (int*)(calloc(64000000, sizeof(int)));
 


 
 
 
 //la scelta (risp) arriva dal menu nel main   //
 
if(risp==1) {                                               //CIFRATURA
 
  inseriscimessaggio();
  inseriscichiave();
  
  
  int bit = covertiinbitmessaggio();
  int bi = bit;
  
  while (bi > 0) { bi = bi-64; g++;} //g conta quante volte ci sta il 64
  for(int z = bit; z < g*64; z++){ binary[z] = 0; }  //l'ultimo blocco viene completato con bit a 0
  
  
  if(bit > 64){  inserisci_vettore_iniziale();    //se bit >64 attiva il metodo di funzionamento C.B.C. .
                 coverti_in_bit_vettore();
                 Chiper_Block_Chaining_IV(bit, g); }
  
  
  permutazioneiniziale();      
  
  sinistra_e_destra_messaggio();
  
  convertiinbitchiave();
  
  permuted_Choice_1();   
  
  sinistra_e_destra_chiave();
  
                                                         //INIZIO DELLE FASI
  
  for(int fase=0; fase<16; fase++) {
  
     
     espanzione_permutazione(fase);   
  
  
     if(fase == 0 ) { shiftPos(fase); } if(fase == 1 ) { shiftPos(fase); }//shift di 1
     if(fase == 8 ) { shiftPos(fase); } if(fase == 15) { shiftPos(fase); }
     
     if(fase == 2 ){ shiftPos2(fase); } if(fase == 3 ){ shiftPos2(fase); } if(fase == 4 ){ shiftPos2(fase); } //shift di 2
     if(fase == 5 ){ shiftPos2(fase); } if(fase == 6 ){ shiftPos2(fase); } if(fase == 7 ){ shiftPos2(fase); }
     if(fase == 9 ){ shiftPos2(fase); } if(fase == 10){ shiftPos2(fase); } if(fase == 11){ shiftPos2(fase); }
     if(fase == 12){ shiftPos2(fase); } if(fase == 13){ shiftPos2(fase); } if(fase == 14){ shiftPos2(fase); }
                                         
     
     permuted_Choice_2();  
  
     operazioneXOR(); //XOR tra la chiave(48 bit) e la destra del messaggio dopo una permutazione/espanzione (48 bit)
  
     s_box();   //ne entrano 6 ne escono 4 
     s_box_2();
     s_box_3();
     s_box_4();
     s_box_5();
     s_box_6();
     s_box_7();
     s_box_8();  //quindi, da 48 a 32 bit
  
     permutazione();  //permutazione P
  
     XOR_sinistra_e_destra_testo();  
  
     free(sinistramessaggio);                               //sinistra messaggio = destramessaggio 
     sinistramessaggio = (int*)(malloc(sizeof(int*) *32));
     for(int i=0; i<32; i++){ sinistramessaggio[i] = destramessaggio[i]; }
  
  
     free(destramessaggio);                           //destra messaggio = xor  sinistra e destra messaggio   
     destramessaggio = (int*)(malloc(sizeof(int*) *32));
     for(int j=0; j<32; j++){ destramessaggio[j] = xor_sinistra_destra_messaggio[j]; }
  
  
     nuovadestra();    //messaggio
     nuovasinistra();  //messaggio
  
  
     free(sinistrachiave);                               // sinistra della chiave = la vecchia con scorrimento a sinistra 
     sinistrachiave = (int*)(malloc(sizeof(int*) *28));
     for(int a=0; a<28; a++){ sinistrachiave[a] = shiftsinistrachiave[a]; }
     //nuovasinistrachiave();
  
  
     free(destrachiave);                             // detsra della chiave = la vecchia con scorrimento a sinistra
     destrachiave   = (int*)(malloc(sizeof(int*) *28));
     for(int b=0; b<28; b++){ destrachiave[b] = shiftdestrachiave[b]; }
     //nuovadestrachiave();
     
     
  
      free(destramessaggio_con_espanzione);
      free(shiftdestrachiave);
      free(shiftsinistrachiave);
      free(chiaveinChoice2);
      free(chiaveinChoice2_permutata);
      free(testo_xor_chiave);
      free(testo_in_box);
      free(permutazioneP);
      free(xor_sinistra_destra_messaggio);
      free(newbinary);        
      free(Knewbinary);        
      newbinary                      = (int*)(malloc(sizeof(int*) *100));
      Knewbinary                     = (int*)(malloc(sizeof(int*) *100));
      destramessaggio_con_espanzione = (int*)(malloc(sizeof(int*) *48));
      shiftdestrachiave              = (int*)(malloc(sizeof(int*) *28));
      shiftsinistrachiave            = (int*)(malloc(sizeof(int*) *28)); 
      chiaveinChoice2                = (int*)(malloc(sizeof(int*) *56)); //chiave riunita prima della Choice 2 (56 bit)
      chiaveinChoice2_permutata      = (int*)(malloc(sizeof(int*) *48)); 
      testo_xor_chiave               = (int*)(malloc(sizeof(int*) *48));
      testo_in_box                   = (int*)(malloc(sizeof(int*) *32));
      permutazioneP                  = (int*)(malloc(sizeof(int*) *32));
      xor_sinistra_destra_messaggio  = (int*)(malloc(sizeof(int*) *32)); 
      
   }//fasi
   
   bit_swap();   //in fine si scambiano 
   
   
   permutazioneiniziale_inversa(0); //subbiscono un ultima permutazione 
   
   stampablocchi(0);
   
   free(vettoreinbinary);
   free(Kconvertibinary); 
   free(convertibinary);
   
   convertibinary  = (int**)(malloc(sizeof(int*) *26));
   for(int i = 0; i < 26; i++) { *(convertibinary + i) = (int*)malloc(sizeof(int) *8);  }
  
   Kconvertibinary = (int**)(malloc(sizeof(int*) *26)); 
   for(int i = 0; i < 26; i++){ *(Kconvertibinary + i) = (int*)malloc(sizeof(int) *8); }
 
   vettoreinbinary = (int**)(malloc(sizeof(int*) *26)); 
   for(int i = 0; i < 26; i++){ *(vettoreinbinary + i) = (int*)malloc(sizeof(int) *8); }
   
   
     free(sinistramessaggio);  sinistramessaggio = (int*)(malloc(sizeof(int*) *32));
     free(destramessaggio); destramessaggio = (int*)(malloc(sizeof(int*) *32));
     
     free(newbinary); newbinary  = (int*)(malloc(sizeof(int*) *1000));
     free(Knewbinary); Knewbinary  = (int*)(malloc(sizeof(int*) *1000));
     
     free(bitswap);  bitswap =  (int*)(malloc(sizeof(int*) *64));
     free(Kbinary); Kbinary    = (int*)(malloc(sizeof(int*) *1000));
     
     
         
   
     
    if(bit < 65) { salva_testo_cifrato(1); return 0; }              //se i bit del messaggio < 64  exit
   
   

    for(int s=1; s<g; s++){      //numero di blocchi , dal blocco 1 a n       n=g.
    
  //alle funzioni passo (s) il numero del blocco, che con una semplice moltiplicazione lavorano su quei nuemri identifica il blocco
   //es: blocco 3 = da 128 a 192  
   
   Chiper_Block_Chaining(s);   
   
   permutazioneiniziale_cbc(s);
  
   sinistra_e_destra_messaggio();
  
   convertiinbitchiave();
   permuted_Choice_1();
   sinistra_e_destra_chiave();
  
   for(int fase=0; fase<16; fase++) {
  
     
     espanzione_permutazione(fase);
  
     if(fase== 0 ) { shiftPos(fase); } if(fase== 1 ) { shiftPos(fase); } //shift di 1
     if(fase== 8 ) { shiftPos(fase); } if(fase== 15) { shiftPos(fase); }
     
     if(fase== 2 ){ shiftPos2(fase); } if(fase== 3 ){ shiftPos2(fase); } if(fase== 4 ){ shiftPos2(fase); } //shift di 2
     if(fase== 5 ){ shiftPos2(fase); } if(fase== 6 ){ shiftPos2(fase); } if(fase== 7 ){ shiftPos2(fase); }
     if(fase== 9 ){ shiftPos2(fase); } if(fase== 10){ shiftPos2(fase); } if(fase== 11){ shiftPos2(fase); }
     if(fase== 12){ shiftPos2(fase); } if(fase== 13){ shiftPos2(fase); } if(fase== 14){ shiftPos2(fase); }
                                         
     
     permuted_Choice_2();
  
     operazioneXOR();
  
     s_box();
     s_box_2(); 
     s_box_3();
     s_box_4();
     s_box_5();
     s_box_6();
     s_box_7();
     s_box_8();
  
     permutazione();
  
     XOR_sinistra_e_destra_testo();
  
     free(sinistramessaggio); sinistramessaggio = (int*)(malloc(sizeof(int*) *32));
     for(int i=0; i<32; i++){ sinistramessaggio[i] = destramessaggio[i]; }
  
  
     free(destramessaggio);  destramessaggio = (int*)(malloc(sizeof(int*) *32));
     for(int j=0; j<32; j++){ destramessaggio[j] = xor_sinistra_destra_messaggio[j]; }
  
  
     nuovadestra();
     nuovasinistra();
  
  
     free(sinistrachiave);    sinistrachiave = (int*)(malloc(sizeof(int*) *28));
     for(int a=0; a<28; a++){ sinistrachiave[a] = shiftsinistrachiave[a]; }
  
  
  
     free(destrachiave);      destrachiave   = (int*)(malloc(sizeof(int*) *28));
     for(int b=0; b<28; b++){ destrachiave[b] = shiftdestrachiave[b]; }
    
     
     

      free(destramessaggio_con_espanzione);
      free(shiftdestrachiave);
      free(shiftsinistrachiave);
      free(chiaveinChoice2);
      free(chiaveinChoice2_permutata);
      free(testo_xor_chiave);
      free(testo_in_box);
      free(permutazioneP);
      free(xor_sinistra_destra_messaggio);
      free(newbinary);                 newbinary    = (int*)(malloc(sizeof(int*) *100));
      
      free(Knewbinary);                 Knewbinary = (int*)(malloc(sizeof(int*) *100));
     
     
      destramessaggio_con_espanzione = (int*)(malloc(sizeof(int*) *48));
      shiftdestrachiave              = (int*)(malloc(sizeof(int*) *28));
      shiftsinistrachiave            = (int*)(malloc(sizeof(int*) *28)); 
      chiaveinChoice2                = (int*)(malloc(sizeof(int*) *56)); //chiave riunita prima della Choice 2
      chiaveinChoice2_permutata      = (int*)(malloc(sizeof(int*) *48));
      testo_xor_chiave               = (int*)(malloc(sizeof(int*) *48));
      testo_in_box                   = (int*)(malloc(sizeof(int*) *32));
      permutazioneP                  = (int*)(malloc(sizeof(int*) *32));
      xor_sinistra_destra_messaggio  = (int*)(malloc(sizeof(int*) *32)); 
     } 
     
     
      
      bit_swap(); 
   
      free(permutazioneinversa);  permutazioneinversa = (int*)(malloc(sizeof(int*) *64));
   
      permutazioneiniziale_inversa(s);
     
      stampablocchi(s);
   
   
   
      free(testo_xor_testo_successivo); testo_xor_testo_successivo = (int*)(malloc(sizeof(int*) *64));
      free(bitswap);                    bitswap                    = (int*)(malloc(sizeof(int*) *64));
      free(sinistramessaggio);          sinistramessaggio          = (int*)(malloc(sizeof(int*) *32));
      free(destramessaggio);            destramessaggio            = (int*)(malloc(sizeof(int*) *32));
     
   
   }// cifratura
   salva_testo_cifrato(g);
 }
  
  
  
  
if(risp==2) {                                         //decifratura
  
  long bit = inseriscimessaggio_d();
  if(bit < 0) return 0;   //intero.txt mancante o non valido: torna al menu
  
  inseriscichiave();
 
  permutazioneiniziale_d(0,0);
 
  sinistra_e_destra_messaggio();

  convertiinbitchiave();
  permuted_Choice_1();
  sinistra_e_destra_chiave();
 
     
  for(int fase=0; fase<16; fase++) {
  
   espanzione_permutazione(fase);
                                                             //shift a destra.
     if(fase== 0 ) { schift_d0(fase);   }  //shift di 0      
     
     if(fase== 1 ) { shiftPos_d(fase); } if(fase== 8 ) { shiftPos_d(fase); } if(fase== 15) { shiftPos_d(fase); } //shift di 1
         
     if(fase== 2 ){ shiftPos2_d(fase); } if(fase== 3 ){ shiftPos2_d(fase); } if(fase== 4 ){ shiftPos2_d(fase);}//shift di 2
     if(fase== 5 ){ shiftPos2_d(fase); } if(fase== 6 ){ shiftPos2_d(fase); } if(fase== 7 ){ shiftPos2_d(fase); }
     if(fase== 9 ){ shiftPos2_d(fase); } if(fase== 10){ shiftPos2_d(fase); } if(fase== 11){ shiftPos2_d(fase); }
     if(fase== 12){ shiftPos2_d(fase); } if(fase== 13){ shiftPos2_d(fase); } if(fase== 14){ shiftPos2_d(fase); } 
     
     permuted_Choice_2();
  
     operazioneXOR();
  
     s_box();
     s_box_2();
     s_box_3();
     s_box_4();
     s_box_5();
     s_box_6();
     s_box_7();
     s_box_8();
  
     permutazione();
  
     XOR_sinistra_e_destra_testo();
  
  
     free(sinistramessaggio); sinistramessaggio = (int*)(malloc(sizeof(int*) *32));
     for(int i=0; i<32; i++){ sinistramessaggio[i] = destramessaggio[i]; }
     
  
     free(destramessaggio);  destramessaggio = (int*)(malloc(sizeof(int*) *32)); 
     for(int j=0; j<32; j++){ destramessaggio[j] = xor_sinistra_destra_messaggio[j]; }
  
     nuovadestra();
     nuovasinistra();
 
     free(sinistrachiave); sinistrachiave = (int*)(malloc(sizeof(int*) *28));
     for(int a=0; a<28; a++){ sinistrachiave[a] = shiftsinistrachiave[a]; }  nuovasinistrachiave();
 
     free(destrachiave); destrachiave   = (int*)(malloc(sizeof(int*) *28));
     for(int b=0; b<28; b++){   destrachiave[b] = shiftdestrachiave[b]; }    nuovadestrachiave();
    
        
     free(destramessaggio_con_espanzione); free(shiftdestrachiave); free(shiftsinistrachiave);            
     free(chiaveinChoice2_permutata);      free(testo_xor_chiave);  free(testo_in_box);free(permutazioneP); 
     free(xor_sinistra_destra_messaggio);  free(newbinary);         free(Knewbinary);                    
     free(chiaveinChoice2);
     
     newbinary                      = (int*)(malloc(sizeof(int*) *100));  Knewbinary       = (int*)(malloc(sizeof(int*) *100));
     destramessaggio_con_espanzione = (int*)(malloc(sizeof(int*) *48));   shiftdestrachiave = (int*)(malloc(sizeof(int*) *28));
     shiftsinistrachiave            = (int*)(malloc(sizeof(int*) *28));   chiaveinChoice2   = (int*)(malloc(sizeof(int*) *56)); 
     chiaveinChoice2_permutata      = (int*)(malloc(sizeof(int*) *48));   testo_xor_chiave  = (int*)(malloc(sizeof(int*) *48));
     testo_in_box                   = (int*)(malloc(sizeof(int*) *32));   permutazioneP     = (int*)(malloc(sizeof(int*) *32));
     xor_sinistra_destra_messaggio  = (int*)(malloc(sizeof(int*) *32));
  }
     
     
  bit_swap(); 
  
  permutazioneiniziale_inversa(0);
  
   
  
  
  long bi = bit;
  
  while (bi > 0) { bi = bi-64; g++;}
  
  
  
  
  if(bit < 65) {                                 
                 stampablocchi_decifratura(-1);
                 da_binario_a_lettera_decifratura(0);
                 stampa_messaggio_decifrato(1);
                 return 0;
                }
  
  
   inserisci_vettore_iniziale();     
   coverti_in_bit_vettore();
   Chiper_Block_Chaining_IV_decifratura(bit, g);
   stampablocchi_decifratura(0);
                
                
   da_binario_a_lettera_decifratura(0);
  
  
  
                 
     for(int s=1; s<g; s++){ 
    
     permutazioneiniziale_d(0, s);
  
  
     sinistra_e_destra_messaggio();
  
  
     convertiinbitchiave();
     permuted_Choice_1();
     sinistra_e_destra_chiave();
  
     for(int fase=0; fase<16; fase++) {
  
     
     espanzione_permutazione(fase);
  
     if(fase== 0 ) { schift_d0(fase);   }  //shift di 0      
     if(fase== 1 ) { shiftPos_d(fase); } if(fase== 8 ) { shiftPos_d(fase); } if(fase== 15) { shiftPos_d(fase); }//shift di 1     
     if(fase== 2 ){ shiftPos2_d(fase); } if(fase== 3 ){ shiftPos2_d(fase); } if(fase== 4 ){ shiftPos2_d(fase); }//shift di 2
     if(fase== 5 ){ shiftPos2_d(fase); } if(fase== 6 ){ shiftPos2_d(fase); } if(fase== 7 ){ shiftPos2_d(fase); }
     if(fase== 9 ){ shiftPos2_d(fase); } if(fase== 10){ shiftPos2_d(fase); } if(fase== 11){ shiftPos2_d(fase); }
     if(fase== 12){ shiftPos2_d(fase); } if(fase== 13){ shiftPos2_d(fase); } if(fase== 14){ shiftPos2_d(fase); }
     
     
     permuted_Choice_2();
  
     operazioneXOR();
  
     s_box();
     s_box_2();
     s_box_3();
     s_box_4();
     s_box_5();
     s_box_6();
     s_box_7();
     s_box_8();
  
     permutazione();
  
     XOR_sinistra_e_destra_testo();
  
     free(sinistramessaggio);
     sinistramessaggio = (int*)(malloc(sizeof(int*) *32));
     for(int i=0; i<32; i++){ sinistramessaggio[i] = destramessaggio[i]; }
  
  
     free(destramessaggio);
     destramessaggio = (int*)(malloc(sizeof(int*) *32));
     for(int j=0; j<32; j++){ destramessaggio[j] = xor_sinistra_destra_messaggio[j]; }
  
  
     nuovadestra();
     nuovasinistra();
  
  
     free(sinistrachiave);
     sinistrachiave = (int*)(malloc(sizeof(int*) *28));
     for(int a=0; a<28; a++){ sinistrachiave[a] = shiftsinistrachiave[a]; }
     //nuovasinistrachiave();
  
  
     free(destrachiave);
     destrachiave   = (int*)(malloc(sizeof(int*) *28));
     for(int b=0; b<28; b++){ destrachiave[b] = shiftdestrachiave[b]; }
     //nuovadestrachiave();
     
     
     
   //if (fase < 15) {
      free(destramessaggio_con_espanzione);
      free(shiftdestrachiave);
      free(shiftsinistrachiave);
      free(chiaveinChoice2);
      free(chiaveinChoice2_permutata);
      free(testo_xor_chiave);
      free(testo_in_box);
      free(permutazioneP);
      free(xor_sinistra_destra_messaggio);
      free(newbinary);        
      free(Knewbinary);        
      newbinary    = (int*)(malloc(sizeof(int*) *100));
      Knewbinary = (int*)(malloc(sizeof(int*) *100));
      destramessaggio_con_espanzione = (int*)(malloc(sizeof(int*) *48));
      shiftdestrachiave              = (int*)(malloc(sizeof(int*) *28));
      shiftsinistrachiave            = (int*)(malloc(sizeof(int*) *28)); 
      chiaveinChoice2                = (int*)(malloc(sizeof(int*) *56)); //chiave riunita prima della Choice 2
      chiaveinChoice2_permutata      = (int*)(malloc(sizeof(int*) *48));
      testo_xor_chiave               = (int*)(malloc(sizeof(int*) *48));
      testo_in_box                   = (int*)(malloc(sizeof(int*) *32));
      permutazioneP                  = (int*)(malloc(sizeof(int*) *32));
      xor_sinistra_destra_messaggio  = (int*)(malloc(sizeof(int*) *32)); //}
      
   }//fasi
    
    free(bitswap);  bitswap =  (int*)(malloc(sizeof(int*) *64));
    permutazioneinversa            = (int*)(malloc(sizeof(int*) *64));
    
    
    
   bit_swap(); 
   
  
   
   permutazioneiniziale_inversa(s);
   
   
   xor_testo_cifrato_iniziale_testo_decifrato_successivo(s);
   stampablocchi_decifratura(s);
   
   for(int d=0; d<g; d++){ da_binario_a_lettera_decifratura(d);  }
   
   
   
   
     free(sinistramessaggio);  sinistramessaggio = (int*)(malloc(sizeof(int*) *32));
     free(destramessaggio); destramessaggio = (int*)(malloc(sizeof(int*) *32));
     
     free(newbinary); newbinary  = (int*)(malloc(sizeof(int*) *1000));
     free(Knewbinary); Knewbinary  = (int*)(malloc(sizeof(int*) *1000));
     
     free(bitswap);  bitswap =  (int*)(malloc(sizeof(int*) *64));
     free(Kbinary); Kbinary    = (int*)(malloc(sizeof(int*) *1000));
     
    
     
     
     } //blocchi
     
     stampa_messaggio_decifrato(g);
  
  }// decifratura
  return 0;
}//main







void xor_testo_cifrato_iniziale_testo_decifrato_successivo(int s){

    s = s-1; 
    
int b = s*64;//da 0 a n

int c = b+64;//da 64 a n                     //messaggio_d              =  da 0 a n 
                               //testo_decifrato_blocchi  =  da 64 a n
                               // permutazioneinversa[i]  = da 0 a 64
for(int i=0; i<64; i++){
testo_decifrato_blocchi[i+c] =  messaggio_d[i+b] ^ permutazioneinversa[i]; }
//                    da 64 a n          da 0 a n                 da 0 a 64

//printf("\n\n___________________________________________\n\n");
printf("\n\n-XOR tra 64 bit di testo da decifrare precedente e i decifrati del blocco sucessivo:\n\n messaggio da decifrare precedente:\n\t________\n\n\t");


for(int a=0; a< 64; a++){    printf("%d", messaggio_d[a+b]);
if(a==7) printf("\n\t");if(a==15) printf("\n\t"); if(a==23) printf("\n\t");
if(a==31) printf("\n\t");if(a==39) printf("\n\t");if(a==47) printf("\n\t");
if(a==55) printf("\n\t");  }
printf("\n\t________\n\t-64 bit\n\n\t");

printf("\n\n messaggio uscito dal des:\n\t________\n\n\t");
for(int a=0; a< 64; a++){    printf("%d", permutazioneinversa[a]);
if(a==7) printf("\n\t");if(a==15) printf("\n\t"); if(a==23) printf("\n\t");
if(a==31) printf("\n\t");if(a==39) printf("\n\t");if(a==47) printf("\n\t");
if(a==55) printf("\n\t");  }
printf("\n\t________\n\t-64 bit\n\n\t");

printf("\n\n\t -XOR  \n\t________\n\n\t");
for(int a=0; a< 64; a++){    printf("%d", testo_decifrato_blocchi[a+c]);  
           
if(a==7) printf("\n\t");if(a==15) printf("\n\t"); if(a==23) printf("\n\t");
if(a==31) printf("\n\t");if(a==39) printf("\n\t");if(a==47) printf("\n\t");
if(a==55) printf("\n\t");  }
printf("\n\t________\n\t-64 bit\n\n\t");
}








void Chiper_Block_Chaining_IV_decifratura(int b, int g){

 int nblocchi = g;
 int bit = b;
 
 int contablocchi = nblocchi * 64; // n di blocchi x 64 = nbit totali divisibili x 64
   
   printf("\n\n___________________________________________\n\n");
   
   printf("\n\n-XOR tra un vettore di inizializzazzione IV con il primo blocco di testo decifrato:\n\t______\n\n\t");

  for(int i=0; i< 64 ; i++){ testo_decifrato_blocchi[i] = permutazioneinversa[i] ^ vettorebinary[i]; }
  for(int a=0; a< 64; a++){ printf("%d", testo_decifrato_blocchi[a] );
                           
   if(a==7) printf("\n\t");  if(a==15) printf("\n\t"); if(a==23) printf("\n\t");
   if(a==31) printf("\n\t"); if(a==39) printf("\n\t");  if(a==47) printf("\n\t");
   if(a==55) printf("\n\t");
    }
printf("\n\t______\n\t-64 bit\n\n\t");
}








void Chiper_Block_Chaining_IV(int b, int g){

 int nblocchi = g;
 int bit = b;
 
 int contablocchi = nblocchi * 64;
   
   printf("\n\n___________________________________________\n\n");
   
   printf("\n\n-XOR tra un vettore di inizializzazzione IV con il primo blocco di testo in chiaro:\n\t________\n\n\t");

   
    // printf("\n\n%d\n\n", contablocchi);
  for(int i=0; i< 64 ; i++){ testo_xor_IV[i] = vettorebinary[i] ^ binary[i]; }  //xor tra il  vettore e i primi 64 bit del testo
  
 for(int a=64; a< contablocchi; a++){ testo_xor_IV[a] = binary[a];   } //conserva i bit restanti 
 
                             
 free(binary); binary = (int*)(malloc(sizeof(int*) *64000000));// 1.000.000 blocchi
  
  for(int k=0; k< contablocchi; k++){ binary[k] = testo_xor_IV[k];}

  
                           for(int t=0; t<64; t++){  
                           printf("%d", binary[t]);
                           
                           if(t==7) printf("\n\t");
                           if(t==15) printf("\n\t"); 
                           if(t==23) printf("\n\t");
                           if(t==31) printf("\n\t");
                           if(t==39) printf("\n\t");
                           if(t==47) printf("\n\t");
                           if(t==55) printf("\n\t");
                          }
                       
                          {printf("\n\t________\n\t-64 bit\n\n\t");}
}







void Chiper_Block_Chaining(int b){
 int counter = b;

  int pos = 64 * counter;


          
  printf("\n\n___________________________________________\n\n- parte successiva del messaggio: \n\t________\n\t"); 


  for(int a=0; a< 64; a++){printf("%d", binary[a+pos]);
                           if(a==7) printf("\n\t");
                           if(a==15) printf("\n\t"); 
                           if(a==23) printf("\n\t");
                           if(a==31) printf("\n\t");
                           if(a==39) printf("\n\t");
                           if(a==47) printf("\n\t");
                           if(a==55) printf("\n\t"); }
  printf("\n\n___________________________________________\n\n");                
  printf("\n\n -XOR: testo cifrato con i 64 bit di testo successivo \n\t________\n\t");


  for(int i=0; i<64; i++) {

  testo_xor_testo_successivo[i] = permutazioneinversa[i] ^ binary[i+pos];


  printf("%d", testo_xor_testo_successivo[i]);
  if(i==7) printf("\n\t");
  if(i==15) printf("\n\t"); 
  if(i==23) printf("\n\t");
  if(i==31) printf("\n\t");
  if(i==39) printf("\n\t");
  if(i==47) printf("\n\t");
  if(i==55) printf("\n\t");
  }
 printf("\n\t________\n\t-64 bit\n\n\t");
 printf("\n\n blocco %d xor %d\n\n", b, b+1); 
}






void inserisci_vettore_iniziale(){
    printf("\n\n___________________________________________\n\n");
    printf("-Inserisci il vettore di inizializzazione (8 lettere minuscole).\n\n\t-vettore: ");
    leggi_parola("vettore", vettore, 8, 1);
}







void coverti_in_bit_vettore(){

  char alfabeto[26] = {'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};
  int i, j, h;
  int c = 0;
  printf("\n\n___________________________________________\n\n");
  printf("\n\n\tVettore iniziale\n\t-IV: \n\t________\n\n\t");
  for (i=0 ; i<(strlen(vettore)+1); i++){

  if (vettore[i] == alfabeto[0]){    //lettera  a

*(vettoreinbinary[0]+0)  = 0;
*(vettoreinbinary[0]+1)  = 1;
*(vettoreinbinary[0]+2)  = 1;
*(vettoreinbinary[0]+3)  = 0;
*(vettoreinbinary[0]+4)  = 0;
*(vettoreinbinary[0]+5)  = 0;
*(vettoreinbinary[0]+6)  = 0;
*(vettoreinbinary[0]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[0]+j));  
    vettorebinary[c] = *(vettoreinbinary[0]+j);
    c++;
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[1]){    //lettera  b

*(vettoreinbinary[1]+0)  = 0;
*(vettoreinbinary[1]+1)  = 1;
*(vettoreinbinary[1]+2)  = 1;
*(vettoreinbinary[1]+3)  = 0;
*(vettoreinbinary[1]+4)  = 0;
*(vettoreinbinary[1]+5)  = 0;
*(vettoreinbinary[1]+6)  = 1;
*(vettoreinbinary[1]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[1]+j)); 
    vettorebinary[c] = *(vettoreinbinary[1]+j);
      c++;  
 }
printf("\n\t");
}




if (vettore[i] == alfabeto[2]){    //lettera  c

*(vettoreinbinary[2]+0)  = 0;
*(vettoreinbinary[2]+1)  = 1;
*(vettoreinbinary[2]+2)  = 1;
*(vettoreinbinary[2]+3)  = 0;
*(vettoreinbinary[2]+4)  = 0;
*(vettoreinbinary[2]+5)  = 0;
*(vettoreinbinary[2]+6)  = 1;
*(vettoreinbinary[2]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[2]+j)); 
     vettorebinary[c] = *(vettoreinbinary[2]+j);
      c++;   
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[3]){    //lettera  d

*(vettoreinbinary[3]+0)  = 0;
*(vettoreinbinary[3]+1)  = 1;
*(vettoreinbinary[3]+2)  = 1;
*(vettoreinbinary[3]+3)  = 0;
*(vettoreinbinary[3]+4)  = 0;
*(vettoreinbinary[3]+5)  = 1;
*(vettoreinbinary[3]+6)  = 0;
*(vettoreinbinary[3]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[3]+j)); 
     vettorebinary[c] = *(vettoreinbinary[3]+j);
      c++;   
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[4]){    //lettera  e

*(vettoreinbinary[4]+0)  = 0;
*(vettoreinbinary[4]+1)  = 1;
*(vettoreinbinary[4]+2)  = 1;
*(vettoreinbinary[4]+3)  = 0;
*(vettoreinbinary[4]+4)  = 0;
*(vettoreinbinary[4]+5)  = 1;
*(vettoreinbinary[4]+6)  = 0;
*(vettoreinbinary[4]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[4]+j)); 
     vettorebinary[c] = *(vettoreinbinary[4]+j);
      c++;   
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[5]){    //lettera  f

*(vettoreinbinary[5]+0)  = 0;
*(vettoreinbinary[5]+1)  = 1;
*(vettoreinbinary[5]+2)  = 1;
*(vettoreinbinary[5]+3)  = 0;
*(vettoreinbinary[5]+4)  = 0;
*(vettoreinbinary[5]+5)  = 1;
*(vettoreinbinary[5]+6)  = 1;
*(vettoreinbinary[5]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[5]+j));
     vettorebinary[c] = *(vettoreinbinary[5]+j);   
      c++; 
 }
printf("\n\t");
}

if (vettore[i] == alfabeto[6]){    //lettera  g

*(vettoreinbinary[6]+0)  = 0;
*(vettoreinbinary[6]+1)  = 1;
*(vettoreinbinary[6]+2)  = 1;
*(vettoreinbinary[6]+3)  = 0;
*(vettoreinbinary[6]+4)  = 0;
*(vettoreinbinary[6]+5)  = 1;
*(vettoreinbinary[6]+6)  = 1;
*(vettoreinbinary[6]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[6]+j)); 
     vettorebinary[c] = *(vettoreinbinary[6]+j);  
      c++; 
 }
printf("\n\t");
}

if (vettore[i] == alfabeto[7]){    //lettera  h

*(vettoreinbinary[7]+0)  = 0;
*(vettoreinbinary[7]+1)  = 1;
*(vettoreinbinary[7]+2)  = 1;
*(vettoreinbinary[7]+3)  = 0;
*(vettoreinbinary[7]+4)  = 1;
*(vettoreinbinary[7]+5)  = 0;
*(vettoreinbinary[7]+6)  = 0;
*(vettoreinbinary[7]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[7]+j)); 
     vettorebinary[c] = *(vettoreinbinary[7]+j);
      c++;   
 }
printf("\n\t");
}

if (vettore[i] == alfabeto[8]){    //lettera  i

*(vettoreinbinary[8]+0)  = 0;
*(vettoreinbinary[8]+1)  = 1;
*(vettoreinbinary[8]+2)  = 1;
*(vettoreinbinary[8]+3)  = 0;
*(vettoreinbinary[8]+4)  = 1;
*(vettoreinbinary[8]+5)  = 0;
*(vettoreinbinary[8]+6)  = 0;
*(vettoreinbinary[8]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[8]+j)); 
     vettorebinary[c] = *(vettoreinbinary[8]+j);  
      c++; 
 }
printf("\n\t");
}





if (vettore[i] == alfabeto[9]){    //lettera  j

*(vettoreinbinary[9]+0)  = 0;
*(vettoreinbinary[9]+1)  = 1;
*(vettoreinbinary[9]+2)  = 1;
*(vettoreinbinary[9]+3)  = 0;
*(vettoreinbinary[9]+4)  = 1;
*(vettoreinbinary[9]+5)  = 0;
*(vettoreinbinary[9]+6)  = 1;
*(vettoreinbinary[9]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[9]+j));  
     vettorebinary[c] = *(vettoreinbinary[9]+j); 
      c++; 
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[10]){    //lettera  k

*(vettoreinbinary[10]+0)  = 0;
*(vettoreinbinary[10]+1)  = 1;
*(vettoreinbinary[10]+2)  = 1;
*(vettoreinbinary[10]+3)  = 0;
*(vettoreinbinary[10]+4)  = 1;
*(vettoreinbinary[10]+5)  = 0;
*(vettoreinbinary[10]+6)  = 1;
*(vettoreinbinary[10]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[10]+j));  
     vettorebinary[c] = *(vettoreinbinary[10]+j); 
      c++; 
 }
printf("\n\t");
}



if (vettore[i] == alfabeto[11]){    //lettera  l

*(vettoreinbinary[11]+0)  = 0;
*(vettoreinbinary[11]+1)  = 1;
*(vettoreinbinary[11]+2)  = 1;
*(vettoreinbinary[11]+3)  = 0;
*(vettoreinbinary[11]+4)  = 1;
*(vettoreinbinary[11]+5)  = 1;
*(vettoreinbinary[11]+6)  = 0;
*(vettoreinbinary[11]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[11]+j)); 
     vettorebinary[c] = *(vettoreinbinary[11]+j);
      c++;   
 }
printf("\n\t");
}



if (vettore[i] == alfabeto[12]){    //lettera  m

*(vettoreinbinary[12]+0)  = 0;
*(vettoreinbinary[12]+1)  = 1;
*(vettoreinbinary[12]+2)  = 1;
*(vettoreinbinary[12]+3)  = 0;
*(vettoreinbinary[12]+4)  = 1;
*(vettoreinbinary[12]+5)  = 1;
*(vettoreinbinary[12]+6)  = 0;
*(vettoreinbinary[12]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[12]+j));
     vettorebinary[c] = *(vettoreinbinary[12]+j);
      c++;    
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[13]){    //lettera  n

*(vettoreinbinary[13]+0)  = 0;
*(vettoreinbinary[13]+1)  = 1;
*(vettoreinbinary[13]+2)  = 1;
*(vettoreinbinary[13]+3)  = 0;
*(vettoreinbinary[13]+4)  = 1;
*(vettoreinbinary[13]+5)  = 1;
*(vettoreinbinary[13]+6)  = 1;
*(vettoreinbinary[13]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[13]+j));  
     vettorebinary[c] = *(vettoreinbinary[13]+j); 
      c++; 
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[14]){    //lettera  o

*(vettoreinbinary[14]+0)  = 0;
*(vettoreinbinary[14]+1)  = 1;
*(vettoreinbinary[14]+2)  = 1;
*(vettoreinbinary[14]+3)  = 0;
*(vettoreinbinary[14]+4)  = 1;
*(vettoreinbinary[14]+5)  = 1;
*(vettoreinbinary[14]+6)  = 1;
*(vettoreinbinary[14]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[14]+j));
     vettorebinary[c] = *(vettoreinbinary[14]+j);   
      c++; 
 }
printf("\n\t");
}









if (vettore[i] == alfabeto[15]){    //lettera  p

*(vettoreinbinary[15]+0)  = 0;
*(vettoreinbinary[15]+1)  = 1;
*(vettoreinbinary[15]+2)  = 1;
*(vettoreinbinary[15]+3)  = 1;
*(vettoreinbinary[15]+4)  = 0;
*(vettoreinbinary[15]+5)  = 0;
*(vettoreinbinary[15]+6)  = 0;
*(vettoreinbinary[15]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[15]+j));
     vettorebinary[c] = *(vettoreinbinary[15]+j); 
      c++;   
 }
printf("\n\t");
}



if (vettore[i] == alfabeto[16]){    //lettera  q

*(vettoreinbinary[16]+0)  = 0;
*(vettoreinbinary[16]+1)  = 1;
*(vettoreinbinary[16]+2)  = 1;
*(vettoreinbinary[16]+3)  = 1;
*(vettoreinbinary[16]+4)  = 0;
*(vettoreinbinary[16]+5)  = 0;
*(vettoreinbinary[16]+6)  = 0;
*(vettoreinbinary[16]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[16]+j));
     vettorebinary[c] = *(vettoreinbinary[16]+j); 
      c++;   
 }
printf("\n\t");
}
fflush(stdin);
if (vettore[i] == alfabeto[17]){    //lettera  r

*(vettoreinbinary[17]+0)  = 0;//,1,1,1,0,0,1,0;
*(vettoreinbinary[17]+1)  = 1;
*(vettoreinbinary[17]+2)  = 1;
*(vettoreinbinary[17]+3)  = 1;
*(vettoreinbinary[17]+4)  = 0;
*(vettoreinbinary[17]+5)  = 0;
*(vettoreinbinary[17]+6)  = 1;
*(vettoreinbinary[17]+7)  = 0;

for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[17]+j));
     vettorebinary[c] = *(vettoreinbinary[17]+j);
      c++;    
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[18]){    //lettera  s

*(vettoreinbinary[18]+0)  = 0;
*(vettoreinbinary[18]+1)  = 1;
*(vettoreinbinary[18]+2)  = 1;
*(vettoreinbinary[18]+3)  = 1;
*(vettoreinbinary[18]+4)  = 0;
*(vettoreinbinary[18]+5)  = 0;
*(vettoreinbinary[18]+6)  = 1;
*(vettoreinbinary[18]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[18]+j));
     vettorebinary[c] = *(vettoreinbinary[18]+j);
      c++;    
 }
printf("\n\t");
}





if (vettore[i] == alfabeto[19]){    //lettera  t

*(vettoreinbinary[19]+0)  = 0;
*(vettoreinbinary[19]+1)  = 1;
*(vettoreinbinary[19]+2)  = 1;
*(vettoreinbinary[19]+3)  = 1;
*(vettoreinbinary[19]+4)  = 0;
*(vettoreinbinary[19]+5)  = 1;
*(vettoreinbinary[19]+6)  = 0;
*(vettoreinbinary[19]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[19]+j)); 
     vettorebinary[c] = *(vettoreinbinary[19]+j);
      c++;   
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[20]){    //lettera  u

*(vettoreinbinary[20]+0)  = 0;
*(vettoreinbinary[20]+1)  = 1;
*(vettoreinbinary[20]+2)  = 1;
*(vettoreinbinary[20]+3)  = 1;
*(vettoreinbinary[20]+4)  = 0;
*(vettoreinbinary[20]+5)  = 1;
*(vettoreinbinary[20]+6)  = 0;
*(vettoreinbinary[20]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[20]+j)); 
     vettorebinary[c] = *(vettoreinbinary[20]+j);
      c++;   
 }
printf("\n\t");
}

if (vettore[i] == alfabeto[21]){    //lettera  v

*(vettoreinbinary[21]+0)  = 0;
*(vettoreinbinary[21]+1)  = 1;
*(vettoreinbinary[21]+2)  = 1;
*(vettoreinbinary[21]+3)  = 1;
*(vettoreinbinary[21]+4)  = 0;
*(vettoreinbinary[21]+5)  = 1;
*(vettoreinbinary[21]+6)  = 1;
*(vettoreinbinary[21]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[21]+j)); 
       vettorebinary[c] = *(vettoreinbinary[21]+j);
      c++;   
 }
printf("\n\t");
}

if (vettore[i] == alfabeto[22]){    //lettera  w

*(vettoreinbinary[22]+0)  = 0;
*(vettoreinbinary[22]+1)  = 1;
*(vettoreinbinary[22]+2)  = 1;
*(vettoreinbinary[22]+3)  = 1;
*(vettoreinbinary[22]+4)  = 0;
*(vettoreinbinary[22]+5)  = 1;
*(vettoreinbinary[22]+6)  = 1;
*(vettoreinbinary[22]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[22]+j));
       vettorebinary[c] = *(vettoreinbinary[22]+j);
      c++;    
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[23]){    //lettera  x

*(vettoreinbinary[23]+0)  = 0;
*(vettoreinbinary[23]+1)  = 1;
*(vettoreinbinary[23]+2)  = 1;
*(vettoreinbinary[23]+3)  = 1;
*(vettoreinbinary[23]+4)  = 1;
*(vettoreinbinary[23]+5)  = 0;
*(vettoreinbinary[23]+6)  = 0;
*(vettoreinbinary[23]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[23]+j)); 
       vettorebinary[c] = *(vettoreinbinary[23]+j); 
      c++;  
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[24]){    //lettera y
   
*(vettoreinbinary[24]+0)  = 0;
*(vettoreinbinary[24]+1)  = 1;
*(vettoreinbinary[24]+2)  = 1;
*(vettoreinbinary[24]+3)  = 1;
*(vettoreinbinary[24]+4)  = 1;
*(vettoreinbinary[24]+5)  = 0;
*(vettoreinbinary[24]+6)  = 0;
*(vettoreinbinary[24]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[24]+j));
       vettorebinary[c] = *(vettoreinbinary[24]+j);  
    c++; 
 }
printf("\n\t");
}


if (vettore[i] == alfabeto[25]){    //lettera z

*(vettoreinbinary[25]+0)  = 0;
*(vettoreinbinary[25]+1)  = 1;
*(vettoreinbinary[25]+2)  = 1;
*(vettoreinbinary[25]+3)  = 1;
*(vettoreinbinary[25]+4)  = 1;
*(vettoreinbinary[25]+5)  = 0;
*(vettoreinbinary[25]+6)  = 1;
*(vettoreinbinary[25]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(vettoreinbinary[25]+j)); 
       vettorebinary[c] = *(vettoreinbinary[25]+j);
       c++;
 }
 printf("\n\t");
 }
 
 }
 
printf("________\n\t-%d bit\n", c);
}



void da_binario_a_lettera(){
int count = 0;
printf("\t-il messaggio decifrato è: ");
for(int i=0; i<64; i+=8) {
if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'a';
   printf("%c", messaggio[count]); }
                                    
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'b';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'c';
   printf("%c", messaggio[count]); }
   
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'd';
   printf("%c", messaggio[count]); }
   
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'e';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'f';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'g';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'h';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'i';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'j';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'k';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'l';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'm';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'n';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 0 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'o';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'p';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'q';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'r';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 's';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 't';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'u';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'v';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 0 && 
   permutazioneinversa[i+5] == 1 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'w';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 0)        {  messaggio[count] = 'x';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 0 && 
   permutazioneinversa[i+7] == 1)        {  messaggio[count] = 'y';
   printf("%c", messaggio[count]); }
   
   if(permutazioneinversa[i]   == 0 && 
   permutazioneinversa[i+1] == 1 && 
   permutazioneinversa[i+2] == 1 && 
   permutazioneinversa[i+3] == 1 && 
   permutazioneinversa[i+4] == 1 && 
   permutazioneinversa[i+5] == 0 && 
   permutazioneinversa[i+6] == 1 && 
   permutazioneinversa[i+7] == 0){  messaggio[count] = 'z';
   printf("%c", messaggio[count]); }
   
   
   count++;
   
   
   }
printf("\n\n\n________________________________\n\n\n");
}





void da_binario_a_lettera_decifratura(int s){
int c = s*64;
int count = 0;
printf("\t-il messaggio decifrato è: ");
for(int i=0; i<64; i+=8) {
if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'a';
   printf("%c", messaggio[count+c]); }
                                    
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'b';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'c';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'd';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'e';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'f';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'g';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'h';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'i';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'j';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'k';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'l';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'm';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'n';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 0 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'o';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'p';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'q';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'r';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 's';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 't';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'u';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'v';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 0 && 
   testo_decifrato_blocchi[i+5+c] == 1 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'w';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 0)        {  messaggio[count+c] = 'x';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 0 && 
   testo_decifrato_blocchi[i+7+c] == 1)        {  messaggio[count+c] = 'y';
   printf("%c", messaggio[count+c]); }
   
   if(testo_decifrato_blocchi[i+c]   == 0 && 
   testo_decifrato_blocchi[i+1+c] == 1 && 
   testo_decifrato_blocchi[i+2+c] == 1 && 
   testo_decifrato_blocchi[i+3+c] == 1 && 
   testo_decifrato_blocchi[i+4+c] == 1 && 
   testo_decifrato_blocchi[i+5+c] == 0 && 
   testo_decifrato_blocchi[i+6+c] == 1 && 
   testo_decifrato_blocchi[i+7+c] == 0){  messaggio[count+c] = 'z';
   printf("%c", messaggio[count+c]); }
   
   
   count++;
   
   
   }
printf("\n\n\n________________________________\n\n\n");
}


/*
void da_binario_a_lettera_d(int s){
int count= 0;
printf("\t-il messaggio decifrato è: ");
for(int i=0; i<64; i+=8) {
if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'a';
   printf("%c", messaggio[count]); }
                                    
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'b';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'c';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i] == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'd';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'e';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'f';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'g';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'h';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'i';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'j';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'k';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'l';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'm';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'n';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 0 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'o';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'p';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'q';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'r';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 's';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 't';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'u';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'v';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 0 && 
   testo_decifrato_blocchi[i+5] == 1 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'w';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 0)        {  messaggio[count] = 'x';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 0 && 
   testo_decifrato_blocchi[i+7] == 1)        {  messaggio[count] = 'y';
   printf("%c", messaggio[count]); }
   
   if(testo_decifrato_blocchi[i]   == 0 && 
   testo_decifrato_blocchi[i+1] == 1 && 
   testo_decifrato_blocchi[i+2] == 1 && 
   testo_decifrato_blocchi[i+3] == 1 && 
   testo_decifrato_blocchi[i+4] == 1 && 
   testo_decifrato_blocchi[i+5] == 0 && 
   testo_decifrato_blocchi[i+6] == 1 && 
   testo_decifrato_blocchi[i+7] == 0){  messaggio[count] = 'z';
   printf("%c", messaggio[count]); }
   
   
   count++;
   
   
   }
printf("\n\n\n________________________________\n\n\n");
}
*/

void schift_d0(int f){
  int fase = f;
  int c=0; //conta il numero di bit 

  printf("\n\n-chiave destra con scorrimento a destra, bit ruotati: 0    fase:%d\n\t_______\n\n\t", fase+1);
  for (int i=0; i<28; i++){

  shiftdestrachiave[i] = destrachiave[i];
  shiftsinistrachiave[i] = sinistrachiave[i];
  
  
  
    printf("%d", shiftdestrachiave[i]);
    if(i==6) printf("\n\t");
    if(i==13) printf("\n\t");
    if(i==20) printf("\n\t");
    c++;
  } 
  printf("\n\t_______\n\t-%d bit\n\n", c);


 printf("\n\n-chiave sinistra con scorrimento a destra, bit ruotati: 0    fase:%d\n\t________\n\n\t", fase+1);
  int e=0;
  for(int d=0; d<28; d++){ 
     printf("%d", shiftsinistrachiave[d]);
     if(d==6) printf("\n\t");
     if(d==13) printf("\n\t");
     if(d==20) printf("\n\t");
     e++;
  } 
  printf("\n\t________\n\t-%d bit\n\n", e);
  printf("\n\n");





}











void shiftPos_d(int f){
  int fase = f;
  printf("\n\n___________________________________________\n\n");
  
  shiftdestrachiave[0] = destrachiave[27];
  for(int i=27; i>0; i--){
     shiftdestrachiave[i] = destrachiave[i-1];
  }

  printf("\n\n-chiave destra con scorrimento a destra, bit ruotati: 1    fase:%d\n\t_______\n\n\t", fase+1);
  int c=0;
  for(int i=0; i<28; i++){ 
    printf("%d", shiftdestrachiave[i]);
    if(i==6) printf("\n\t");
    if(i==13) printf("\n\t");
    if(i==20) printf("\n\t");
    c++;
  } 
  printf("\n\t_______\n\t-%d bit\n\n", c);
  printf("\n\n");


    shiftsinistrachiave[0] = sinistrachiave[27];
  for(int a=27; a>0; a--){
     shiftsinistrachiave[a] = sinistrachiave[a-1];
  }
  

  printf("\n\n-chiave sinistra con scorrimento a destra, bit ruotati: 1    fase:%d\n\t________\n\n\t", f+1);
  int e=0;
  for(int d=0; d<28; d++){ 
     printf("%d", shiftsinistrachiave[d]);
     if(d==6) printf("\n\t");
     if(d==13) printf("\n\t");
     if(d==20) printf("\n\t");
     e++;
  } 
  printf("\n\t________\n\t-%d bit\n\n", e);
  printf("\n\n");
  }
  
  
  
  
  
  
  
void shiftPos2_d(int f){


 printf("\n\n___________________________________________\n\n");
  
  shiftdestrachiave[0] = destrachiave[26];
  shiftdestrachiave[1] = destrachiave[27];
  for(int a=27; a>1; a--){
     shiftdestrachiave[a] = destrachiave[a-2];
  }
 

  printf("\n\n-chiave destra con scorrimento a destra, bit ruotati: 2    fase:%d\n\t_______\n\n\t", f+1);
  int c=0;
  for(int l=0; l<28; l++){ 
    printf("%d", shiftdestrachiave[l]);
    if(l==6) printf("\n\t");
    if(l==13) printf("\n\t");
    if(l==20) printf("\n\t");
    c++;
  } 
  printf("\n\t_______\n\t-%d bit\n\n", c);
  printf("\n\n");


  shiftsinistrachiave[0] = sinistrachiave[26];
  shiftsinistrachiave[1] = sinistrachiave[27];
  for(int b=0; b<26; b++){
     shiftsinistrachiave[b+2] = sinistrachiave[b];
  }

  printf("\n\n-chiave sinistra con scorrimento a destre, bit ruotati: 2      fase:%d\n\t________\n\n\t", f+1);
  int e=0;
  for(int g=0; g<28; g++){ 
     printf("%d", shiftsinistrachiave[g]);
     if(g==6) printf("\n\t");
     if(g==13) printf("\n\t");
     if(g==20) printf("\n\t");
     e++;
  } 
  printf("\n\t________\n\t-%d bit\n\n", e);
  printf("\n\n");
}











void permutazioneiniziale_d(int b, int g){
int c = g*64; //g = numero del blocco da 0 a n

for(int i=0; i<64; i++){

if(messaggio_d[i+c] == 49){ messaggio_d[i+c]=1; }
if(messaggio_d[i+c] == 48){ messaggio_d[i+c]=0; }

printf("%d", messaggio_d[i+c]);
}

newbinary[0] = messaggio_d[57+c];  
newbinary[1] = messaggio_d[49+c]; 
newbinary[2] = messaggio_d[41+c];
newbinary[3] = messaggio_d[33+c];
newbinary[4] = messaggio_d[25+c];
newbinary[5] = messaggio_d[17+c];
newbinary[6] = messaggio_d[9+c];
newbinary[7] = messaggio_d[1+c];  

newbinary[8] = messaggio_d[59+c];
newbinary[9] = messaggio_d[51+c];
newbinary[10] = messaggio_d[43+c];
newbinary[11] = messaggio_d[35+c];
newbinary[12] = messaggio_d[27+c];
newbinary[13] = messaggio_d[19+c];
newbinary[14] = messaggio_d[11+c];
newbinary[15] = messaggio_d[3+c]; 

newbinary[16] = messaggio_d[61+c];
newbinary[17] = messaggio_d[53+c];
newbinary[18] = messaggio_d[45+c];
newbinary[19] = messaggio_d[37+c];
newbinary[20] = messaggio_d[29+c];
newbinary[21] = messaggio_d[21+c];
newbinary[22] = messaggio_d[13+c];
newbinary[23] = messaggio_d[5+c]; 

newbinary[24] = messaggio_d[63+c];
newbinary[25] = messaggio_d[55+c];
newbinary[26] = messaggio_d[47+c];
newbinary[27] = messaggio_d[39+c];
newbinary[28] = messaggio_d[31+c];
newbinary[29] = messaggio_d[23+c];
newbinary[30] = messaggio_d[15+c]; 
newbinary[31] = messaggio_d[7+c]; 

newbinary[32] = messaggio_d[56+c];
newbinary[33] = messaggio_d[48+c];
newbinary[34] = messaggio_d[40+c];
newbinary[35] = messaggio_d[32+c];
newbinary[36] = messaggio_d[24+c];
newbinary[37] = messaggio_d[16+c];
newbinary[38] = messaggio_d[8+c];
newbinary[39] = messaggio_d[0+c]; 

newbinary[40] = messaggio_d[58+c];
newbinary[41] = messaggio_d[50+c];
newbinary[42] = messaggio_d[42+c];
newbinary[43] = messaggio_d[34+c];
newbinary[44] = messaggio_d[26+c];
newbinary[45] = messaggio_d[18+c];
newbinary[46] = messaggio_d[10+c];
newbinary[47] = messaggio_d[2+c]; 

newbinary[48] = messaggio_d[60+c];
newbinary[49] = messaggio_d[52+c];
newbinary[50] = messaggio_d[44+c];
newbinary[51] = messaggio_d[36+c];
newbinary[52] = messaggio_d[28+c];
newbinary[53] = messaggio_d[20+c];
newbinary[54] = messaggio_d[12+c];
newbinary[55] = messaggio_d[4+c]; 

newbinary[56] = messaggio_d[62+c];
newbinary[57] = messaggio_d[54+c];
newbinary[58] = messaggio_d[46+c];
newbinary[59] = messaggio_d[38+c];
newbinary[60] = messaggio_d[30+c];
newbinary[61] = messaggio_d[22+c];
newbinary[62] = messaggio_d[14+c];
newbinary[63] = messaggio_d[6+c]; 

printf("\n\n___________________________________________\n\n");
printf("\n\n\n-permutazione iniziale:\n\t________\n\n\t");
for(int i=0; i<64; i++){
printf("%d", newbinary[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");
if(i==39) printf("\n\t");
if(i==47) printf("\n\t");
if(i==55) printf("\n\t");
}
printf("\n\t________\n\t-64 bit\n\n");

}











void permutazioneiniziale_inversa(int c){


permutazioneinversa[0] = bitswap[39];  // 1    //40 ecc..
permutazioneinversa[1] = bitswap[7]; // 2
permutazioneinversa[2] = bitswap[47];//3
permutazioneinversa[3] = bitswap[15];
permutazioneinversa[4] = bitswap[55];
permutazioneinversa[5] = bitswap[23];
permutazioneinversa[6] = bitswap[63];
permutazioneinversa[7] = bitswap[31];  //8

permutazioneinversa[8] = bitswap[38];
permutazioneinversa[9] = bitswap[6];
permutazioneinversa[10] = bitswap[46];
permutazioneinversa[11] = bitswap[14];
permutazioneinversa[12] = bitswap[54];
permutazioneinversa[13] = bitswap[22];
permutazioneinversa[14] = bitswap[62];
permutazioneinversa[15] = bitswap[30]; //16

permutazioneinversa[16] = bitswap[37];
permutazioneinversa[17] = bitswap[5];
permutazioneinversa[18] = bitswap[45];
permutazioneinversa[19] = bitswap[13];
permutazioneinversa[20] = bitswap[53];
permutazioneinversa[21] = bitswap[21];
permutazioneinversa[22] = bitswap[61];
permutazioneinversa[23] = bitswap[29]; //26

permutazioneinversa[24] = bitswap[36];
permutazioneinversa[25] = bitswap[4];
permutazioneinversa[26] = bitswap[44];
permutazioneinversa[27] = bitswap[12];
permutazioneinversa[28] = bitswap[52];
permutazioneinversa[29] = bitswap[20];
permutazioneinversa[30] = bitswap[60]; 
permutazioneinversa[31] = bitswap[28]; //32

permutazioneinversa[32] = bitswap[35];
permutazioneinversa[33] = bitswap[3];
permutazioneinversa[34] = bitswap[43];
permutazioneinversa[35] = bitswap[11];
permutazioneinversa[36] = bitswap[51];
permutazioneinversa[37] = bitswap[19];
permutazioneinversa[38] = bitswap[59];
permutazioneinversa[39] = bitswap[27]; //40

permutazioneinversa[40] = bitswap[34];
permutazioneinversa[41] = bitswap[2];
permutazioneinversa[42] = bitswap[42];
permutazioneinversa[43] = bitswap[10];
permutazioneinversa[44] = bitswap[50];
permutazioneinversa[45] = bitswap[18];
permutazioneinversa[46] = bitswap[58];
permutazioneinversa[47] = bitswap[26]; //48

permutazioneinversa[48] = bitswap[33];
permutazioneinversa[49] = bitswap[1];
permutazioneinversa[50] = bitswap[41];
permutazioneinversa[51] = bitswap[9];
permutazioneinversa[52] = bitswap[49];
permutazioneinversa[53] = bitswap[17];
permutazioneinversa[54] = bitswap[57];
permutazioneinversa[55] = bitswap[25]; //56

permutazioneinversa[56] = bitswap[32];
permutazioneinversa[57] = bitswap[0];
permutazioneinversa[58] = bitswap[40];
permutazioneinversa[59] = bitswap[8];
permutazioneinversa[60] = bitswap[48];
permutazioneinversa[61] = bitswap[16];
permutazioneinversa[62] = bitswap[56];
permutazioneinversa[63] = bitswap[24]; //64
//permutazioneinversa[64] = '\0';

printf("\n\n___________________________________________\n\n");
printf("\n\n\n-permutazione iniziale inversa:\n\t________\n\n\t");
for(int i=0; i<64; i++){
printf("%d", permutazioneinversa[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");
if(i==39) printf("\n\t");
if(i==47) printf("\n\t");
if(i==55) printf("\n\t");
}
printf("\n\t________\n\t-64 bit\n\n");
printf("\n\n________________________________ \n\n\n");

}








void stampablocchi_decifratura(int c){


int contatore = c;
int pos = contatore*64;

int posmes = pos-64;


for(int i=0; i< 64; i++){ 

             if(contatore == -1) { testo_decifrato_blocchi[i]     =  permutazioneinversa[i];}//da 0 a 64
              
            //if(contatore > 0) { testo_decifrato_blocchi[i+pos] = permutazioneinversa[i] ^ messaggio_d[i+posmes];}
                                                     // da 64 a n                                      da 0 a n
               }
                          
 if(contatore == -1){
 
  printf("\n\n\n___________________________________________________________________________________\n\n\n\n\t-numero di blocchi  %d: \n\n", contatore+2); 


               
       for(int a=0; a<contatore+2; a++){
               
 printf("\n\n\t-blocco %d:\n________________________________________________________________\n\n", a+1);
              
               
               int valoreiniziale = 64*a;
               int valorefineblocco = (64*a) + 64;
               
 for(int b = valoreiniziale; b < valorefineblocco; b++){     printf("%d", testo_decifrato_blocchi[b]); } 
               
               printf("\n________________________________________________________________\n");
               
               }   }else{
                                         
                                           
                              

printf("\n\n\n___________________________________________________________________________________\n\n\n\n\t-numero di blocchi  %d: \n\n", contatore+1); 


               
               for(int a=0; a<contatore+1; a++){
               
               printf("\n\n\t-blocco %d:\n________________________________________________________________\n\n", a+1);
              
               
               int valoreiniziale = 64*a;
               int valorefineblocco = (64*a) + 64;
               
               for(int b = valoreiniziale; b < valorefineblocco; b++){     printf("%d", testo_decifrato_blocchi[b]); } 
               
               printf("\n________________________________________________________________\n");
               
               } 
             } 
               printf("\n\n\n");


}

void stampablocchi(int c){
int contatore = c;
int pos = contatore*64;
for(int f=0; f<64; f++){    printf("%d", permutazioneinversa[f] );  }



for(int i=0; i< 64; i++){ if(contatore == 0) { testo_cifrato[i]     =  permutazioneinversa[i];}
                          if(contatore > 0) { testo_cifrato[i+pos]  =  permutazioneinversa[i];}
                        }
                          
printf("  -64 bit.\n ________________________________________________________________\n\n\n");

//if (contatore == 0) {printf("\n\n");}
                                          
                                           
                              

printf("\n\n\n___________________________________________________________________________________\n\n\n\n\t-numero di blocchi  %d: \n\n", contatore+1); 


               int contablocchi = 1; 
               for(int a=0; a<contatore+1; a++){
               
               printf("\n\n\t-blocco %d:\n________________________________________________________________\n\n", contablocchi);
               contablocchi++;
               
               int valoreiniziale = 64*a;
               int valorefineblocco = (64*a) + 64;
               
               for(int b=valoreiniziale; b<valorefineblocco; b++){     printf("%d", testo_cifrato[b]); } 
               
               printf("\n________________________________________________________________\n");
               
               } 
              
               printf("\n\n\n");     
}                                







void bit_swap(){
printf("\n\n\n_________________________________________FINE DELLE FASI_________________________________________\n\n\n");

printf("\n\n-parte sinistra e destra si invertono:\n\t_______\n\n\t");
for(int i=0; i<64; i++){
if(i<32){
bitswap[i] = destramessaggio[i]; 
printf("%d", bitswap[i]);
}
if(i>=32){

bitswap[i] = sinistramessaggio[i-32]; 
printf("%d", bitswap[i]);
}
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");
if(i==39) printf("\n\t");
if(i==47) printf("\n\t");
if(i==55) printf("\n\t");
} 
printf("\n\t_______\n\t-64 bit\n\n\t");



}







void nuovadestrachiave(){
printf("\n\n-nuova destra della chiave :\n\t________\n\n\t");
for(int i=0; i<28; i++){ 
printf("%d", destrachiave[i]);
if(i==6) printf("\n\t");
if(i==13) printf("\n\t");
if(i==20) printf("\n\t");
if(i==28) printf("\n\t");
} 
printf("\n\t_______\n\t-28 bit\n\n");
}





void nuovasinistrachiave(){
printf("\n\n-nuova sinistra della chiave :\n\t________\n\n\t");
for(int i=0; i<28; i++){ 
printf("%d", sinistrachiave[i]);
if(i==6) printf("\n\t");
if(i==13) printf("\n\t");
if(i==20) printf("\n\t");
if(i==28) printf("\n\t");
} 
printf("\n\t_______\n\t-28 bit\n\n");
}




void nuovadestra(){
printf("\n\n-nuova destra del messaggio:\n\t________\n\n\t");
for(int i=0; i<32; i++){
printf("%d", destramessaggio[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
}
printf("\n\t________\n\t-32 bit\n\n\n");
}






void nuovasinistra(){
printf("\n\n-nuova sinistra del messaggio:\n\t________\n\n\t");
for(int i=0; i<32; i++){
printf("%d", sinistramessaggio[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
}
printf("\n\t________\n\t-32 bit\n\n\n");
}











void XOR_sinistra_e_destra_testo(){
printf("\n\n___________________________________________\n\n");
printf("\n\n-XOR tra il risultato della permutazione e la sinistra del messaggio:\n\t________\n\n\t");

for(int i=0; i<32; i++){
xor_sinistra_destra_messaggio[i] = sinistramessaggio[i] ^ permutazioneP[i];
printf("%d", xor_sinistra_destra_messaggio[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
}
printf("\n\t________\n\t-32 bit\n\n\n");
printf("\n\n___________________________________________\n\n");
}













void permutazione(){

permutazioneP[0] = testo_in_box[15];  // 1 
permutazioneP[1] = testo_in_box[6]; // 2
permutazioneP[2] = testo_in_box[19];//3
permutazioneP[3] = testo_in_box[20];
permutazioneP[4] = testo_in_box[28];
permutazioneP[5] = testo_in_box[11];
permutazioneP[6] = testo_in_box[27];
permutazioneP[7] = testo_in_box[16];  //8

permutazioneP[8] = testo_in_box[0];
permutazioneP[9] = testo_in_box[14];
permutazioneP[10] = testo_in_box[22];
permutazioneP[11] = testo_in_box[25];
permutazioneP[12] = testo_in_box[4];
permutazioneP[13] = testo_in_box[17];
permutazioneP[14] = testo_in_box[30];
permutazioneP[15] = testo_in_box[9]; //16

permutazioneP[16] = testo_in_box[1];
permutazioneP[17] = testo_in_box[7];
permutazioneP[18] = testo_in_box[23];
permutazioneP[19] = testo_in_box[13];
permutazioneP[20] = testo_in_box[31];
permutazioneP[21] = testo_in_box[26];
permutazioneP[22] = testo_in_box[2];
permutazioneP[23] = testo_in_box[8]; //26

permutazioneP[24] = testo_in_box[18];
permutazioneP[25] = testo_in_box[12];
permutazioneP[26] = testo_in_box[29];
permutazioneP[27] = testo_in_box[5];
permutazioneP[28] = testo_in_box[21];
permutazioneP[29] = testo_in_box[10];
permutazioneP[30] = testo_in_box[3]; 
permutazioneP[31] = testo_in_box[24]; //32

printf("\n\n\n  permutazione P:\n\t________\n\n\t");
for(int i=0; i<32; i++){
printf("%d", permutazioneP[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");
if(i==39) printf("\n\t");
if(i==47) printf("\n\t");
if(i==55) printf("\n\t");
}
printf("\n\t________\n\t-32 bit\n\n");
}






void s_box_8() {                              //      S-BOX 8
printf("___________________________________________\n\n");
printf("\n\n__________________S-BOX 8__________________\n");
int num[2];//i due numeri per individuare la riga
int Num[4];//i restanti 4 per individuare la colonna

int rigabox=0;
int colonna=0;


printf("\n-s-box 8- entrano i seguenti 6 bit: %d%d%d%d%d%d\n", testo_xor_chiave[42], testo_xor_chiave[43], testo_xor_chiave[44], testo_xor_chiave[45], testo_xor_chiave[46], testo_xor_chiave[47]);


num[0] = testo_xor_chiave[42];  
num[1] = testo_xor_chiave[47];  //il primo e l'ultimo decidino la riga nella box


Num[0] = testo_xor_chiave[43];  
Num[1] = testo_xor_chiave[44]; 
Num[2] = testo_xor_chiave[45];  
Num[3] = testo_xor_chiave[46];


if (num[0]==0 && num[1]== 0) { rigabox=0; }
if (num[0]==0 && num[1]== 1) { rigabox=1; }
if (num[0]==1 && num[1]== 0) { rigabox=2; }                   //num = riga
if (num[0]==1 && num[1]== 1) { rigabox=3; }                   //Nun = colonna

 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 0;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 1;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 2;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 3;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 4;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 5;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 6;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 7;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 8;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 9;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 10; }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 11; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 12; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 13; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 14; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 15; }


printf("-riga = %d%d = %d \n-colonna = %d%d%d%d = %d", num[0], num[1], rigabox+1, Num[0], Num[1], Num[2], Num[3], colonna+1);
printf("\n-s-box n.8 il numero corrispondente è: %d\n", s_box8[rigabox][colonna]);


if (s_box8[rigabox][colonna] == 0) { testo_in_box[28] = 0; testo_in_box[29] = 0; testo_in_box[30] = 0; testo_in_box[31] = 0; }// 1
if (s_box8[rigabox][colonna] == 1) { testo_in_box[28] = 0; testo_in_box[29] = 0; testo_in_box[30] = 0; testo_in_box[31] = 1; }
if (s_box8[rigabox][colonna] == 2) { testo_in_box[28] = 0; testo_in_box[29] = 0; testo_in_box[30] = 1; testo_in_box[31] = 0; }
if (s_box8[rigabox][colonna] == 3) { testo_in_box[28] = 0; testo_in_box[29] = 0; testo_in_box[30] = 1; testo_in_box[31] = 1; }
if (s_box8[rigabox][colonna] == 4) { testo_in_box[28] = 0; testo_in_box[29] = 1; testo_in_box[30] = 0; testo_in_box[31] = 0; }
if (s_box8[rigabox][colonna] == 5) { testo_in_box[28] = 0; testo_in_box[29] = 1; testo_in_box[30] = 0; testo_in_box[31] = 1; }
if (s_box8[rigabox][colonna] == 6) { testo_in_box[28] = 0; testo_in_box[29] = 1; testo_in_box[30] = 1; testo_in_box[31] = 0; }
if (s_box8[rigabox][colonna] == 7) { testo_in_box[28] = 0; testo_in_box[29] = 1; testo_in_box[30] = 1; testo_in_box[31] = 1; }
if (s_box8[rigabox][colonna] == 8) { testo_in_box[28] = 1; testo_in_box[29] = 0; testo_in_box[30] = 0; testo_in_box[31] = 0; }
if (s_box8[rigabox][colonna] == 9) { testo_in_box[28] = 1; testo_in_box[29] = 0; testo_in_box[30] = 0; testo_in_box[31] = 1; }
if (s_box8[rigabox][colonna] ==10) { testo_in_box[28] = 1; testo_in_box[29] = 0; testo_in_box[30] = 1; testo_in_box[31] = 0; }
if (s_box8[rigabox][colonna] ==11) { testo_in_box[28] = 1; testo_in_box[29] = 0; testo_in_box[30] = 1; testo_in_box[31] = 1; }
if (s_box8[rigabox][colonna] ==12) { testo_in_box[28] = 1; testo_in_box[29] = 1; testo_in_box[30] = 0; testo_in_box[31] = 0; }
if (s_box8[rigabox][colonna] ==13) { testo_in_box[28] = 1; testo_in_box[29] = 1; testo_in_box[30] = 0; testo_in_box[31] = 1; }
if (s_box8[rigabox][colonna] ==14) { testo_in_box[28] = 1; testo_in_box[29] = 1; testo_in_box[30] = 1; testo_in_box[31] = 0; }
if (s_box8[rigabox][colonna] ==15) { testo_in_box[28] = 1; testo_in_box[29] = 1; testo_in_box[30] = 1; testo_in_box[31] = 1; } //16

printf("\ndalla s-box n.8 escono i seguenti bit: %d%d%d%d\n",  testo_in_box[28], testo_in_box[29], testo_in_box[30], testo_in_box[31]);

printf("___________________________________________\n\n");

printf("\n\t\t\t____    _____");

printf("\n\n-i 32 bit delle s-box : "); 

for(int i=0; i<32; i++){
printf("%d", testo_in_box[i]);

if(i==3)  {printf("    box-1\n\t\t\t");}
if(i==7)  {printf("    box-2\n\t\t\t");}
if(i==11) {printf("    box-3\n\t\t\t");}
if(i==15) {printf("    box-4\n\t\t\t");}
if(i==19) {printf("    box-5\n\t\t\t");}
if(i==23) {printf("    box-6\n\t\t\t");}
if(i==27) {printf("    box-7\n\t\t\t");}

 }
 printf("    box-8\n\t\t\t____    _____\n");
 printf("\n\n___________________________________________\n\n");
printf("\n\n");
}











void s_box_7() {                              //      S-BOX 7
printf("___________________________________________\n\n");
printf("\n\n__________________S-BOX 7__________________\n");
int num[2];//i due numeri per individuare la riga
int Num[4];//i restanti 4 per individuare la colonna

int rigabox=0;
int colonna=0;


printf("\n-s-box 7- entrano i seguenti 6 bit: %d%d%d%d%d%d\n", testo_xor_chiave[36], testo_xor_chiave[37], testo_xor_chiave[38], testo_xor_chiave[39], testo_xor_chiave[40], testo_xor_chiave[41]);


num[0] = testo_xor_chiave[36];  
num[1] = testo_xor_chiave[41];  //il primo e l'ultimo decidino la riga nella box


Num[0] = testo_xor_chiave[37];  
Num[1] = testo_xor_chiave[38]; 
Num[2] = testo_xor_chiave[39];  
Num[3] = testo_xor_chiave[40];

if (num[0]==0 && num[1]== 0) { rigabox=0; }
if (num[0]==0 && num[1]== 1) { rigabox=1; }
if (num[0]==1 && num[1]== 0) { rigabox=2; }                   //num = riga
if (num[0]==1 && num[1]== 1) { rigabox=3; }                   //Nun = colonna

 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 0;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 1;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 2;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 3;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 4;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 5;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 6;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 7;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 8;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 9;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 10; }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 11; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 12; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 13; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 14; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 15; }

printf("-riga = %d%d = %d \n-colonna = %d%d%d%d = %d", num[0], num[1], rigabox+1, Num[0], Num[1], Num[2], Num[3], colonna+1);
printf("\n-s-box n.7 il numero corrispondente è: %d\n", s_box7[rigabox][colonna]);

if (s_box7[rigabox][colonna] == 0) { testo_in_box[24] = 0; testo_in_box[25] = 0; testo_in_box[26] = 0; testo_in_box[27] = 0; }// 1
if (s_box7[rigabox][colonna] == 1) { testo_in_box[24] = 0; testo_in_box[25] = 0; testo_in_box[26] = 0; testo_in_box[27] = 1; }
if (s_box7[rigabox][colonna] == 2) { testo_in_box[24] = 0; testo_in_box[25] = 0; testo_in_box[26] = 1; testo_in_box[27] = 0; }
if (s_box7[rigabox][colonna] == 3) { testo_in_box[24] = 0; testo_in_box[25] = 0; testo_in_box[26] = 1; testo_in_box[27] = 1; }
if (s_box7[rigabox][colonna] == 4) { testo_in_box[24] = 0; testo_in_box[25] = 1; testo_in_box[26] = 0; testo_in_box[27] = 0; }
if (s_box7[rigabox][colonna] == 5) { testo_in_box[24] = 0; testo_in_box[25] = 1; testo_in_box[26] = 0; testo_in_box[27] = 1; }
if (s_box7[rigabox][colonna] == 6) { testo_in_box[24] = 0; testo_in_box[25] = 1; testo_in_box[26] = 1; testo_in_box[27] = 0; }
if (s_box7[rigabox][colonna] == 7) { testo_in_box[24] = 0; testo_in_box[25] = 1; testo_in_box[26] = 1; testo_in_box[27] = 1; }
if (s_box7[rigabox][colonna] == 8) { testo_in_box[24] = 1; testo_in_box[25] = 0; testo_in_box[26] = 0; testo_in_box[27] = 0; }
if (s_box7[rigabox][colonna] == 9) { testo_in_box[24] = 1; testo_in_box[25] = 0; testo_in_box[26] = 0; testo_in_box[27] = 1; }
if (s_box7[rigabox][colonna] ==10) { testo_in_box[24] = 1; testo_in_box[25] = 0; testo_in_box[26] = 1; testo_in_box[27] = 0; }
if (s_box7[rigabox][colonna] ==11) { testo_in_box[24] = 1; testo_in_box[25] = 0; testo_in_box[26] = 1; testo_in_box[27] = 1; }
if (s_box7[rigabox][colonna] ==12) { testo_in_box[24] = 1; testo_in_box[25] = 1; testo_in_box[26] = 0; testo_in_box[27] = 0; }
if (s_box7[rigabox][colonna] ==13) { testo_in_box[24] = 1; testo_in_box[25] = 1; testo_in_box[26] = 0; testo_in_box[27] = 1; }
if (s_box7[rigabox][colonna] ==14) { testo_in_box[24] = 1; testo_in_box[25] = 1; testo_in_box[26] = 1; testo_in_box[27] = 0; }
if (s_box7[rigabox][colonna] ==15) { testo_in_box[24] = 1; testo_in_box[25] = 1; testo_in_box[26] = 1; testo_in_box[27] = 1; } //16

printf("\ndalla s-box n.7 escono i seguenti bit: %d%d%d%d\n",  testo_in_box[24], testo_in_box[25], testo_in_box[26], testo_in_box[27]);
}









void s_box_6() {                              //      S-BOX 6
printf("___________________________________________\n\n");
printf("\n\n__________________S-BOX 6__________________\n");
int num[2];//i due numeri per individuare la riga
int Num[4];//i restanti 4 per individuare la colonna

int rigabox=0;
int colonna=0;


printf("\n-s-box 6- entrano i seguenti 6 bit: %d%d%d%d%d%d\n", testo_xor_chiave[30], testo_xor_chiave[31], testo_xor_chiave[32], testo_xor_chiave[33], testo_xor_chiave[34], testo_xor_chiave[35]);


num[0] = testo_xor_chiave[30];  
num[1] = testo_xor_chiave[35];  //il primo e l'ultimo decidino la riga nella box


Num[0] = testo_xor_chiave[31];  
Num[1] = testo_xor_chiave[32]; 
Num[2] = testo_xor_chiave[33];  
Num[3] = testo_xor_chiave[34];

if (num[0]==0 && num[1]== 0) { rigabox=0; }
if (num[0]==0 && num[1]== 1) { rigabox=1; }
if (num[0]==1 && num[1]== 0) { rigabox=2; }                   //num = riga
if (num[0]==1 && num[1]== 1) { rigabox=3; }                   //Nun = colonna

 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 0;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 1;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 2;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 3;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 4;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 5;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 6;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 7;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 8;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 9;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 10; }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 11; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 12; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 13; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 14; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 15; }

printf("-riga = %d%d = %d \n-colonna = %d%d%d%d = %d", num[0], num[1], rigabox+1, Num[0], Num[1], Num[2], Num[3], colonna+1);
printf("\n-s-box n.6 il numero corrispondente è: %d\n", s_box6[rigabox][colonna]);

if (s_box6[rigabox][colonna] == 0) { testo_in_box[20] = 0; testo_in_box[21] = 0; testo_in_box[22] = 0; testo_in_box[23] = 0; }// 1
if (s_box6[rigabox][colonna] == 1) { testo_in_box[20] = 0; testo_in_box[21] = 0; testo_in_box[22] = 0; testo_in_box[23] = 1; }
if (s_box6[rigabox][colonna] == 2) { testo_in_box[20] = 0; testo_in_box[21] = 0; testo_in_box[22] = 1; testo_in_box[23] = 0; }
if (s_box6[rigabox][colonna] == 3) { testo_in_box[20] = 0; testo_in_box[21] = 0; testo_in_box[22] = 1; testo_in_box[23] = 1; }
if (s_box6[rigabox][colonna] == 4) { testo_in_box[20] = 0; testo_in_box[21] = 1; testo_in_box[22] = 0; testo_in_box[23] = 0; }
if (s_box6[rigabox][colonna] == 5) { testo_in_box[20] = 0; testo_in_box[21] = 1; testo_in_box[22] = 0; testo_in_box[23] = 1; }
if (s_box6[rigabox][colonna] == 6) { testo_in_box[20] = 0; testo_in_box[21] = 1; testo_in_box[22] = 1; testo_in_box[23] = 0; }
if (s_box6[rigabox][colonna] == 7) { testo_in_box[20] = 0; testo_in_box[21] = 1; testo_in_box[22] = 1; testo_in_box[23] = 1; }
if (s_box6[rigabox][colonna] == 8) { testo_in_box[20] = 1; testo_in_box[21] = 0; testo_in_box[22] = 0; testo_in_box[23] = 0; }
if (s_box6[rigabox][colonna] == 9) { testo_in_box[20] = 1; testo_in_box[21] = 0; testo_in_box[22] = 0; testo_in_box[23] = 1; }
if (s_box6[rigabox][colonna] ==10) { testo_in_box[20] = 1; testo_in_box[21] = 0; testo_in_box[22] = 1; testo_in_box[23] = 0; }
if (s_box6[rigabox][colonna] ==11) { testo_in_box[20] = 1; testo_in_box[21] = 0; testo_in_box[22] = 1; testo_in_box[23] = 1; }
if (s_box6[rigabox][colonna] ==12) { testo_in_box[20] = 1; testo_in_box[21] = 1; testo_in_box[22] = 0; testo_in_box[23] = 0; }
if (s_box6[rigabox][colonna] ==13) { testo_in_box[20] = 1; testo_in_box[21] = 1; testo_in_box[22] = 0; testo_in_box[23] = 1; }
if (s_box6[rigabox][colonna] ==14) { testo_in_box[20] = 1; testo_in_box[21] = 1; testo_in_box[22] = 1; testo_in_box[23] = 0; }
if (s_box6[rigabox][colonna] ==15) { testo_in_box[20] = 1; testo_in_box[21] = 1; testo_in_box[22] = 1; testo_in_box[23] = 1; } //16

printf("\ndalla s-box n.6 escono i seguenti bit: %d%d%d%d\n",  testo_in_box[20], testo_in_box[21], testo_in_box[22], testo_in_box[23]);
}








void s_box_5() {                              //      S-BOX 5
printf("___________________________________________\n\n");
printf("\n\n__________________S-BOX 5__________________\n");

int num[2];//i due numeri per individuare la riga
int Num[4];//i restanti 4 per individuare la colonna

int rigabox=0;
int colonna=0;


printf("\n-s-box 5- entrano i seguenti 6 bit: %d%d%d%d%d%d\n", testo_xor_chiave[24], testo_xor_chiave[25], testo_xor_chiave[26], testo_xor_chiave[27], testo_xor_chiave[28], testo_xor_chiave[29]);


num[0] = testo_xor_chiave[24];  
num[1] =  testo_xor_chiave[29];  //il primo e l'ultimo decidino la riga nella box


Num[0] = testo_xor_chiave[25];  
Num[1] =  testo_xor_chiave[26]; 
Num[2] = testo_xor_chiave[27];  
Num[3] =  testo_xor_chiave[28];

if (num[0]==0 && num[1]== 0) { rigabox=0; }
if (num[0]==0 && num[1]== 1) { rigabox=1; }
if (num[0]==1 && num[1]== 0) { rigabox=2; }                   //num = riga
if (num[0]==1 && num[1]== 1) { rigabox=3; }                   //Nun = colonna

 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 0;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 1;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 2;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 3;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 4;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 5;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 6;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 7;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 8;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 9;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 10; }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 11; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 12; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 13; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 14; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 15; }

printf("-riga = %d%d = %d \n-colonna = %d%d%d%d = %d", num[0], num[1], rigabox+1, Num[0], Num[1], Num[2], Num[3], colonna+1);
printf("\n-s-box n.5 il numero corrispondente è: %d\n", s_box5[rigabox][colonna]);

if (s_box5[rigabox][colonna] == 0) { testo_in_box[16] = 0; testo_in_box[17] = 0; testo_in_box[18] = 0; testo_in_box[19] = 0; }// 1
if (s_box5[rigabox][colonna] == 1) { testo_in_box[16] = 0; testo_in_box[17] = 0; testo_in_box[18] = 0; testo_in_box[19] = 1; }
if (s_box5[rigabox][colonna] == 2) { testo_in_box[16] = 0; testo_in_box[17] = 0; testo_in_box[18] = 1; testo_in_box[19] = 0; }
if (s_box5[rigabox][colonna] == 3) { testo_in_box[16] = 0; testo_in_box[17] = 0; testo_in_box[18] = 1; testo_in_box[19] = 1; }
if (s_box5[rigabox][colonna] == 4) { testo_in_box[16] = 0; testo_in_box[17] = 1; testo_in_box[18] = 0; testo_in_box[19] = 0; }
if (s_box5[rigabox][colonna] == 5) { testo_in_box[16] = 0; testo_in_box[17] = 1; testo_in_box[18] = 0; testo_in_box[19] = 1; }
if (s_box5[rigabox][colonna] == 6) { testo_in_box[16] = 0; testo_in_box[17] = 1; testo_in_box[18] = 1; testo_in_box[19] = 0; }
if (s_box5[rigabox][colonna] == 7) { testo_in_box[16] = 0; testo_in_box[17] = 1; testo_in_box[18] = 1; testo_in_box[19] = 1; }
if (s_box5[rigabox][colonna] == 8) { testo_in_box[16] = 1; testo_in_box[17] = 0; testo_in_box[18] = 0; testo_in_box[19] = 0; }
if (s_box5[rigabox][colonna] == 9) { testo_in_box[16] = 1; testo_in_box[17] = 0; testo_in_box[18] = 0; testo_in_box[19] = 1; }
if (s_box5[rigabox][colonna] ==10) { testo_in_box[16] = 1; testo_in_box[17] = 0; testo_in_box[18] = 1; testo_in_box[19] = 0; }
if (s_box5[rigabox][colonna] ==11) { testo_in_box[16] = 1; testo_in_box[17] = 0; testo_in_box[18] = 1; testo_in_box[19] = 1; }
if (s_box5[rigabox][colonna] ==12) { testo_in_box[16] = 1; testo_in_box[17] = 1; testo_in_box[18] = 0; testo_in_box[19] = 0; }
if (s_box5[rigabox][colonna] ==13) { testo_in_box[16] = 1; testo_in_box[17] = 1; testo_in_box[18] = 0; testo_in_box[19] = 1; }
if (s_box5[rigabox][colonna] ==14) { testo_in_box[16] = 1; testo_in_box[17] = 1; testo_in_box[18] = 1; testo_in_box[19] = 0; }
if (s_box5[rigabox][colonna] ==15) { testo_in_box[16] = 1; testo_in_box[17] = 1; testo_in_box[18] = 1; testo_in_box[19] = 1; } //16

printf("\ndalla s-box n.5 escono i seguenti bit: %d%d%d%d\n",  testo_in_box[16], testo_in_box[17], testo_in_box[18], testo_in_box[19]);
}







void s_box_4() {                              //      S-BOX 4
printf("___________________________________________\n\n");
printf("\n\n__________________S-BOX 4__________________\n");
int num[2];//i due numeri per individuare la riga
int Num[4];//i restanti 4 per individuare la colonna

int rigabox=0;
int colonna=0;


printf("\n-s-box 4- entrano i seguenti 6 bit: %d%d%d%d%d%d\n", testo_xor_chiave[18], testo_xor_chiave[19], testo_xor_chiave[20], testo_xor_chiave[21], testo_xor_chiave[22], testo_xor_chiave[23]);


num[0] = testo_xor_chiave[18];  
num[1] =  testo_xor_chiave[23];  //il primo e l'ultimo decidino la riga nella box


Num[0] = testo_xor_chiave[19];  
Num[1] =  testo_xor_chiave[20]; 
Num[2] = testo_xor_chiave[21];  
Num[3] =  testo_xor_chiave[22];

if (num[0]==0 && num[1]== 0) { rigabox=0; }
if (num[0]==0 && num[1]== 1) { rigabox=1; }
if (num[0]==1 && num[1]== 0) { rigabox=2; }                   //num = riga
if (num[0]==1 && num[1]== 1) { rigabox=3; }                   //Nun = colonna

 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 0;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 1;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 2;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 3;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 4;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 5;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 6;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 7;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 8;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 9;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 10; }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 11; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 12; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 13; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 14; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 15; }

printf("-riga = %d%d = %d \n-colonna = %d%d%d%d = %d", num[0], num[1], rigabox+1, Num[0], Num[1], Num[2], Num[3], colonna+1);
printf("\n-s-box n.4 il numero corrispondente è: %d\n", s_box4[rigabox][colonna]);

if (s_box4[rigabox][colonna] == 0) { testo_in_box[12] = 0; testo_in_box[13] = 0; testo_in_box[14] = 0; testo_in_box[15] = 0; }// 1
if (s_box4[rigabox][colonna] == 1) { testo_in_box[12] = 0; testo_in_box[13] = 0; testo_in_box[14] = 0; testo_in_box[15] = 1; }
if (s_box4[rigabox][colonna] == 2) { testo_in_box[12] = 0; testo_in_box[13] = 0; testo_in_box[14] = 1; testo_in_box[15] = 0; }
if (s_box4[rigabox][colonna] == 3) { testo_in_box[12] = 0; testo_in_box[13] = 0; testo_in_box[14] = 1; testo_in_box[15] = 1; }
if (s_box4[rigabox][colonna] == 4) { testo_in_box[12] = 0; testo_in_box[13] = 1; testo_in_box[14] = 0; testo_in_box[15] = 0; }
if (s_box4[rigabox][colonna] == 5) { testo_in_box[12] = 0; testo_in_box[13] = 1; testo_in_box[14] = 0; testo_in_box[15] = 1; }
if (s_box4[rigabox][colonna] == 6) { testo_in_box[12] = 0; testo_in_box[13] = 1; testo_in_box[14] = 1; testo_in_box[15] = 0; }
if (s_box4[rigabox][colonna] == 7) { testo_in_box[12] = 0; testo_in_box[13] = 1; testo_in_box[14] = 1; testo_in_box[15] = 1; }
if (s_box4[rigabox][colonna] == 8) { testo_in_box[12] = 1; testo_in_box[13] = 0; testo_in_box[14] = 0; testo_in_box[15] = 0; }
if (s_box4[rigabox][colonna] == 9) { testo_in_box[12] = 1; testo_in_box[13] = 0; testo_in_box[14] = 0; testo_in_box[15] = 1; }
if (s_box4[rigabox][colonna] ==10) { testo_in_box[12] = 1; testo_in_box[13] = 0; testo_in_box[14] = 1; testo_in_box[15] = 0; }
if (s_box4[rigabox][colonna] ==11) { testo_in_box[12] = 1; testo_in_box[13] = 0; testo_in_box[14] = 1; testo_in_box[15] = 1; }
if (s_box4[rigabox][colonna] ==12) { testo_in_box[12] = 1; testo_in_box[13] = 1; testo_in_box[14] = 0; testo_in_box[15] = 0; }
if (s_box4[rigabox][colonna] ==13) { testo_in_box[12] = 1; testo_in_box[13] = 1; testo_in_box[14] = 0; testo_in_box[15] = 1; }
if (s_box4[rigabox][colonna] ==14) { testo_in_box[12] = 1; testo_in_box[13] = 1; testo_in_box[14] = 1; testo_in_box[15] = 0; }
if (s_box4[rigabox][colonna] ==15) { testo_in_box[12] = 1; testo_in_box[13] = 1; testo_in_box[14] = 1; testo_in_box[15] = 1; } //16

printf("\ndalla s-box n.4 escono i seguenti bit: %d%d%d%d\n",  testo_in_box[12], testo_in_box[13], testo_in_box[14], testo_in_box[15]);
}










void s_box_3() {                              //      S-BOX 3
printf("___________________________________________\n\n");
printf("\n\n__________________S-BOX 3__________________\n");
int num[2];//i due numeri per individuare la riga
int Num[4];//i restanti 4 per individuare la colonna

int rigabox=0;
int colonna=0;


printf("\n-s-box 3- entrano i seguenti 6 bit: %d%d%d%d%d%d\n", testo_xor_chiave[12], testo_xor_chiave[13], testo_xor_chiave[14], testo_xor_chiave[15], testo_xor_chiave[16], testo_xor_chiave[17]);


num[0] = testo_xor_chiave[12];  
num[1] =  testo_xor_chiave[17];  //il primo e l'ultimo decidino la riga nella box


Num[0] = testo_xor_chiave[13];  
Num[1] =  testo_xor_chiave[14]; 
Num[2] = testo_xor_chiave[15];  
Num[3] =  testo_xor_chiave[16];

if (num[0]==0 && num[1]== 0) { rigabox=0; }
if (num[0]==0 && num[1]== 1) { rigabox=1; }
if (num[0]==1 && num[1]== 0) { rigabox=2; }                   //num = riga
if (num[0]==1 && num[1]== 1) { rigabox=3; }                   //Nun = colonna

 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 0;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 1;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 2;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 3;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 4;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 5;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 6;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 7;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 8;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 9;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 10; }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 11; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 12; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 13; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 14; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 15; }

printf("-riga = %d%d = %d \n-colonna = %d%d%d%d = %d", num[0], num[1], rigabox+1, Num[0], Num[1], Num[2], Num[3], colonna+1);
printf("\n-s-box n.3 il numero corrispondente è: %d\n", s_box3[rigabox][colonna]);


if (s_box3[rigabox][colonna] == 0) { testo_in_box[8] = 0; testo_in_box[9] = 0; testo_in_box[10] = 0; testo_in_box[11] = 0; }// 1
if (s_box3[rigabox][colonna] == 1) { testo_in_box[8] = 0; testo_in_box[9] = 0; testo_in_box[10] = 0; testo_in_box[11] = 1; }
if (s_box3[rigabox][colonna] == 2) { testo_in_box[8] = 0; testo_in_box[9] = 0; testo_in_box[10] = 1; testo_in_box[11] = 0; }
if (s_box3[rigabox][colonna] == 3) { testo_in_box[8] = 0; testo_in_box[9] = 0; testo_in_box[10] = 1; testo_in_box[11] = 1; }
if (s_box3[rigabox][colonna] == 4) { testo_in_box[8] = 0; testo_in_box[9] = 1; testo_in_box[10] = 0; testo_in_box[11] = 0; }
if (s_box3[rigabox][colonna] == 5) { testo_in_box[8] = 0; testo_in_box[9] = 1; testo_in_box[10] = 0; testo_in_box[11] = 1; }
if (s_box3[rigabox][colonna] == 6) { testo_in_box[8] = 0; testo_in_box[9] = 1; testo_in_box[10] = 1; testo_in_box[11] = 0; }
if (s_box3[rigabox][colonna] == 7) { testo_in_box[8] = 0; testo_in_box[9] = 1; testo_in_box[10] = 1; testo_in_box[11] = 1; }
if (s_box3[rigabox][colonna] == 8) { testo_in_box[8] = 1; testo_in_box[9] = 0; testo_in_box[10] = 0; testo_in_box[11] = 0; }
if (s_box3[rigabox][colonna] == 9) { testo_in_box[8] = 1; testo_in_box[9] = 0; testo_in_box[10] = 0; testo_in_box[11] = 1; }
if (s_box3[rigabox][colonna] ==10) { testo_in_box[8] = 1; testo_in_box[9] = 0; testo_in_box[10] = 1; testo_in_box[11] = 0; }
if (s_box3[rigabox][colonna] ==11) { testo_in_box[8] = 1; testo_in_box[9] = 0; testo_in_box[10] = 1; testo_in_box[11] = 1; }
if (s_box3[rigabox][colonna] ==12) { testo_in_box[8] = 1; testo_in_box[9] = 1; testo_in_box[10] = 0; testo_in_box[11] = 0; }
if (s_box3[rigabox][colonna] ==13) { testo_in_box[8] = 1; testo_in_box[9] = 1; testo_in_box[10] = 0; testo_in_box[11] = 1; }
if (s_box3[rigabox][colonna] ==14) { testo_in_box[8] = 1; testo_in_box[9] = 1; testo_in_box[10] = 1; testo_in_box[11] = 0; }
if (s_box3[rigabox][colonna] ==15) { testo_in_box[8] = 1; testo_in_box[9] = 1; testo_in_box[10] = 1; testo_in_box[11] = 1; } //16

printf("\ndalla s-box n.3 escono i seguenti bit: %d%d%d%d\n",  testo_in_box[8],testo_in_box[9], testo_in_box[10], testo_in_box[11]);
}









void s_box_2(){                              //      S-BOX 2
printf("___________________________________________\n\n");
printf("\n\n__________________S-BOX 2__________________\n");

int num[2];//i due numeri per individuare la riga
int Num[4];//i restanti 4 per individuare la colonna

int rigabox=0;
int colonna=0;

printf("\n-s-box 2- entrano i seguenti 6 bit: %d%d%d%d%d%d\n", testo_xor_chiave[6], testo_xor_chiave[7], testo_xor_chiave[8], testo_xor_chiave[9], testo_xor_chiave[10], testo_xor_chiave[11]);


num[0] = testo_xor_chiave[6];  
num[1] =  testo_xor_chiave[11];  //il primo e l'ultimo decidino la riga nella box


Num[0] = testo_xor_chiave[7];  
Num[1] =  testo_xor_chiave[8]; 
Num[2] = testo_xor_chiave[9];  
Num[3] =  testo_xor_chiave[10];

if (num[0]==0 && num[1]== 0) { rigabox=0; }
if (num[0]==0 && num[1]== 1) { rigabox=1; }
if (num[0]==1 && num[1]== 0) { rigabox=2; }                   //num = riga
if (num[0]==1 && num[1]== 1) { rigabox=3; }                   //Nun = colonna

 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 0;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 1;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 2;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 3;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 4;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 5;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 6;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 7;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 8;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 9;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 10; }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 11; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 12; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 13; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 14; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 15; }

printf("-riga = %d%d = %d \n-colonna = %d%d%d%d = %d", num[0], num[1], rigabox+1, Num[0], Num[1], Num[2], Num[3], colonna+1);
printf("\n-s-box n.2 il numero corrispondente è: %d\n", s_box2[rigabox][colonna]);

if (s_box2[rigabox][colonna] == 0) { testo_in_box[4] = 0; testo_in_box[5] = 0; testo_in_box[6] = 0; testo_in_box[7] = 0; }// 1
if (s_box2[rigabox][colonna] == 1) { testo_in_box[4] = 0; testo_in_box[5] = 0; testo_in_box[6] = 0; testo_in_box[7] = 1; }
if (s_box2[rigabox][colonna] == 2) { testo_in_box[4] = 0; testo_in_box[5] = 0; testo_in_box[6] = 1; testo_in_box[7] = 0; }
if (s_box2[rigabox][colonna] == 3) { testo_in_box[4] = 0; testo_in_box[5] = 0; testo_in_box[6] = 1; testo_in_box[7] = 1; }
if (s_box2[rigabox][colonna] == 4) { testo_in_box[4] = 0; testo_in_box[5] = 1; testo_in_box[6] = 0; testo_in_box[7] = 0; }
if (s_box2[rigabox][colonna] == 5) { testo_in_box[4] = 0; testo_in_box[5] = 1; testo_in_box[6] = 0; testo_in_box[7] = 1; }
if (s_box2[rigabox][colonna] == 6) { testo_in_box[4] = 0; testo_in_box[5] = 1; testo_in_box[6] = 1; testo_in_box[7] = 0; }
if (s_box2[rigabox][colonna] == 7) { testo_in_box[4] = 0; testo_in_box[5] = 1; testo_in_box[6] = 1; testo_in_box[7] = 1; }
if (s_box2[rigabox][colonna] == 8) { testo_in_box[4] = 1; testo_in_box[5] = 0; testo_in_box[6] = 0; testo_in_box[7] = 0; }
if (s_box2[rigabox][colonna] == 9) { testo_in_box[4] = 1; testo_in_box[5] = 0; testo_in_box[6] = 0; testo_in_box[7] = 1; }
if (s_box2[rigabox][colonna] ==10) { testo_in_box[4] = 1; testo_in_box[5] = 0; testo_in_box[6] = 1; testo_in_box[7] = 0; }
if (s_box2[rigabox][colonna] ==11) { testo_in_box[4] = 1; testo_in_box[5] = 0; testo_in_box[6] = 1; testo_in_box[7] = 1; }
if (s_box2[rigabox][colonna] ==12) { testo_in_box[4] = 1; testo_in_box[5] = 1; testo_in_box[6] = 0; testo_in_box[7] = 0; }
if (s_box2[rigabox][colonna] ==13) { testo_in_box[4] = 1; testo_in_box[5] = 1; testo_in_box[6] = 0; testo_in_box[7] = 1; }
if (s_box2[rigabox][colonna] ==14) { testo_in_box[4] = 1; testo_in_box[5] = 1; testo_in_box[6] = 1; testo_in_box[7] = 0; }
if (s_box2[rigabox][colonna] ==15) { testo_in_box[4] = 1; testo_in_box[5] = 1; testo_in_box[6] = 1; testo_in_box[7] = 1; } //16


printf("\ndalla s-box n.2 escono i seguenti bit: %d%d%d%d\n",  testo_in_box[4],testo_in_box[5], testo_in_box[6], testo_in_box[7]);
}








void s_box(){                                   //S-BOX 1

printf("\n\n__________________S-BOX 1__________________\n\n");

int num[2];
int Num[4];


printf("-s-box 1- entrano i seguenti 6 bit: %d%d%d%d%d%d\n", testo_xor_chiave[0], testo_xor_chiave[1], testo_xor_chiave[2], testo_xor_chiave[3], testo_xor_chiave[4], testo_xor_chiave[5]);

num[0] = testo_xor_chiave[0];  num[1] =  testo_xor_chiave[5];  //il primo e l'ultimo decidino la riga nella box
Num[0] = testo_xor_chiave[1];  Num[1] =  testo_xor_chiave[2]; Num[2] = testo_xor_chiave[3];  Num[3] =  testo_xor_chiave[4];


int rigabox=0;
int colonna=0;

if (num[0]==0 && num[1]== 0) { rigabox=0; }
if (num[0]==0 && num[1]== 1) { rigabox=1; }
if (num[0]==1 && num[1]== 0) { rigabox=2; }                   //num = riga
if (num[0]==1 && num[1]== 1) { rigabox=3; }                   //Nun = riga

 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 0;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 1;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 2;  }
 if (Num[0] == 0 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 3;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 4;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 5;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 6;  }
 if (Num[0] == 0 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 7;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 0) { colonna = 8;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==0 && Num[3]== 1) { colonna = 9;  }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 0) { colonna = 10; }
 if (Num[0] == 1 && Num[1]==0 && Num[2]==1 && Num[3]== 1) { colonna = 11; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 0) { colonna = 12; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==0 && Num[3]== 1) { colonna = 13; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 0) { colonna = 14; }
 if (Num[0] == 1 && Num[1]==1 && Num[2]==1 && Num[3]== 1) { colonna = 15; }

printf("-riga = %d%d = %d \n-colonna = %d%d%d%d = %d", num[0], num[1], rigabox+1, Num[0], Num[1], Num[2], Num[3], colonna+1);
printf("\n-s-box n.1 il numero corrispondente è: %d\n", s_box1[rigabox][colonna]);

if (s_box1[rigabox][colonna] == 0) { testo_in_box[0] = 0; testo_in_box[1] = 0; testo_in_box[2] = 0; testo_in_box[3] = 0; }
if (s_box1[rigabox][colonna] == 1) { testo_in_box[0] = 0; testo_in_box[1] = 0; testo_in_box[2] = 0; testo_in_box[3] = 1; }
if (s_box1[rigabox][colonna] == 2) { testo_in_box[0] = 0; testo_in_box[1] = 0; testo_in_box[2] = 1; testo_in_box[3] = 0; }
if (s_box1[rigabox][colonna] == 3) { testo_in_box[0] = 0; testo_in_box[1] = 0; testo_in_box[2] = 1; testo_in_box[3] = 1; }
if (s_box1[rigabox][colonna] == 4) { testo_in_box[0] = 0; testo_in_box[1] = 1; testo_in_box[2] = 0; testo_in_box[3] = 0; }
if (s_box1[rigabox][colonna] == 5) { testo_in_box[0] = 0; testo_in_box[1] = 1; testo_in_box[2] = 0; testo_in_box[3] = 1; }
if (s_box1[rigabox][colonna] == 6) { testo_in_box[0] = 0; testo_in_box[1] = 1; testo_in_box[2] = 1; testo_in_box[3] = 0; }
if (s_box1[rigabox][colonna] == 7) { testo_in_box[0] = 0; testo_in_box[1] = 1; testo_in_box[2] = 1; testo_in_box[3] = 1; }
if (s_box1[rigabox][colonna] == 8) { testo_in_box[0] = 1; testo_in_box[1] = 0; testo_in_box[2] = 0; testo_in_box[3] = 0; }
if (s_box1[rigabox][colonna] == 9) { testo_in_box[0] = 1; testo_in_box[1] = 0; testo_in_box[2] = 0; testo_in_box[3] = 1; }
if (s_box1[rigabox][colonna] ==10) { testo_in_box[0] = 1; testo_in_box[1] = 0; testo_in_box[2] = 1; testo_in_box[3] = 0; }
if (s_box1[rigabox][colonna] ==11) { testo_in_box[0] = 1; testo_in_box[1] = 0; testo_in_box[2] = 1; testo_in_box[3] = 1; }
if (s_box1[rigabox][colonna] ==12) { testo_in_box[0] = 1; testo_in_box[1] = 1; testo_in_box[2] = 0; testo_in_box[3] = 0; }
if (s_box1[rigabox][colonna] ==13) { testo_in_box[0] = 1; testo_in_box[1] = 1; testo_in_box[2] = 0; testo_in_box[3] = 1; }
if (s_box1[rigabox][colonna] ==14) { testo_in_box[0] = 1; testo_in_box[1] = 1; testo_in_box[2] = 1; testo_in_box[3] = 0; }
if (s_box1[rigabox][colonna] ==15) { testo_in_box[0] = 1; testo_in_box[1] = 1; testo_in_box[2] = 1; testo_in_box[3] = 1; }

printf("\ndalla s-box n.1 escono i seguenti bit: %d%d%d%d\n",  testo_in_box[0],testo_in_box[1], testo_in_box[2], testo_in_box[3]);
}









void operazioneXOR(){
printf("\n\n___________________________________________\n\n");
printf("\n\n-XOR tra chiave e messaggio:\n\t______\n\n\t");
int c=0;
for(int i=0; i<48; i++){

testo_xor_chiave[i] = destramessaggio_con_espanzione[i] ^ chiaveinChoice2_permutata[i];

printf("%d", testo_xor_chiave[i]);
c++;
if(i==5) printf("\n\t");
if(i==11) printf("\n\t");
if(i==17) printf("\n\t");
if(i==23) printf("\n\t");
if(i==29) printf("\n\t");
if(i==35) printf("\n\t");
if(i==41) printf("\n\t");
}
printf("\n\t______\n\t-%d bit\n\n\t", c);
}










void permuted_Choice_2(){
printf("\n\n___________________________________________\n\n");

printf("\n\n-la chiave riunita è:\n\t_______\n\n\t");
for(int i=0; i<56; i++){
if(i<28){
chiaveinChoice2[i] = shiftsinistrachiave[i]; 
printf("%d", chiaveinChoice2[i]);
}
if(i>=28){

chiaveinChoice2[i] = shiftdestrachiave[i-28]; 
printf("%d", chiaveinChoice2[i]);
}
if(i ==6) printf("\n\t");
if(i==13) printf("\n\t");
if(i==20) printf("\n\t");
if(i==27) printf("\n\t");
if(i==34) printf("\n\t");
if(i==41) printf("\n\t");
if(i==48) printf("\n\t");
} 
printf("\n\t_______\n\t-56 bit\n\n\t");

chiaveinChoice2_permutata[0] = chiaveinChoice2[13];   
chiaveinChoice2_permutata[1] = chiaveinChoice2[16]; 
chiaveinChoice2_permutata[2] = chiaveinChoice2[10];
chiaveinChoice2_permutata[3] = chiaveinChoice2[23];
chiaveinChoice2_permutata[4] = chiaveinChoice2[0];
chiaveinChoice2_permutata[5] = chiaveinChoice2[4];   
chiaveinChoice2_permutata[6] = chiaveinChoice2[2]; 
chiaveinChoice2_permutata[7] = chiaveinChoice2[27];

chiaveinChoice2_permutata[8] = chiaveinChoice2[14];
chiaveinChoice2_permutata[9] = chiaveinChoice2[5];
chiaveinChoice2_permutata[10] = chiaveinChoice2[20];   
chiaveinChoice2_permutata[11] = chiaveinChoice2[9]; 
chiaveinChoice2_permutata[12] = chiaveinChoice2[22];
chiaveinChoice2_permutata[13] = chiaveinChoice2[18];
chiaveinChoice2_permutata[14] = chiaveinChoice2[11];
chiaveinChoice2_permutata[15] = chiaveinChoice2[3];
   
chiaveinChoice2_permutata[16] = chiaveinChoice2[25]; 
chiaveinChoice2_permutata[17] = chiaveinChoice2[7];
chiaveinChoice2_permutata[18] = chiaveinChoice2[15];
chiaveinChoice2_permutata[19] = chiaveinChoice2[6];
chiaveinChoice2_permutata[20] = chiaveinChoice2[26];   
chiaveinChoice2_permutata[21] = chiaveinChoice2[19]; 
chiaveinChoice2_permutata[22] = chiaveinChoice2[12];
chiaveinChoice2_permutata[23] = chiaveinChoice2[1];

chiaveinChoice2_permutata[24] = chiaveinChoice2[40];
chiaveinChoice2_permutata[25] = chiaveinChoice2[51];   
chiaveinChoice2_permutata[26] = chiaveinChoice2[30]; 
chiaveinChoice2_permutata[27] = chiaveinChoice2[36];
chiaveinChoice2_permutata[28] = chiaveinChoice2[46];
chiaveinChoice2_permutata[29] = chiaveinChoice2[54];
chiaveinChoice2_permutata[30] = chiaveinChoice2[29];   
chiaveinChoice2_permutata[31] = chiaveinChoice2[39];
 
chiaveinChoice2_permutata[32] = chiaveinChoice2[50];
chiaveinChoice2_permutata[33] = chiaveinChoice2[44];
chiaveinChoice2_permutata[34] = chiaveinChoice2[32];
chiaveinChoice2_permutata[35] = chiaveinChoice2[47];   
chiaveinChoice2_permutata[36] = chiaveinChoice2[43]; 
chiaveinChoice2_permutata[37] = chiaveinChoice2[48];
chiaveinChoice2_permutata[38] = chiaveinChoice2[38];
chiaveinChoice2_permutata[39] = chiaveinChoice2[55];

chiaveinChoice2_permutata[40] = chiaveinChoice2[33];   
chiaveinChoice2_permutata[41] = chiaveinChoice2[52]; 
chiaveinChoice2_permutata[42] = chiaveinChoice2[45];
chiaveinChoice2_permutata[43] = chiaveinChoice2[41];
chiaveinChoice2_permutata[44] = chiaveinChoice2[49];
chiaveinChoice2_permutata[45] = chiaveinChoice2[35];   
chiaveinChoice2_permutata[46] = chiaveinChoice2[28]; 
chiaveinChoice2_permutata[47] = chiaveinChoice2[31];

printf("\n\n-chiave permuted Choice 2:\n\t________\n\n\t");
for(int i=0; i<48; i++){

printf("%d", chiaveinChoice2_permutata[i]);


if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");
if(i==39) printf("\n\t");


}
printf("\n\t________\n\t-48 bit\n\n");
printf("\n\n");
}


 
 void shiftPos2(int f){
 
  
  printf("\n\n___________________________________________\n\n");
  
  shiftdestrachiave[26] = *destrachiave;
  shiftdestrachiave[27] = destrachiave[1];
  for(int p=0; p<26; p++){
     shiftdestrachiave[p] = destrachiave[p+2];
  }
 

  printf("\n\n-chiave destra con scorrimento a sinistra, bit ruotati: 2      fase:%d\n\t_______\n\n\t", f+1);
  int c=0;
  for(int l=0; l<28; l++){ 
    printf("%d", shiftdestrachiave[l]);
    if(l==6) printf("\n\t");
    if(l==13) printf("\n\t");
    if(l==20) printf("\n\t");
    c++;
  } 
  printf("\n\t_______\n\t-%d bit\n\n", c);
  printf("\n\n");


  shiftsinistrachiave[26] = *sinistrachiave;
  shiftsinistrachiave[27] = sinistrachiave[1];
  for(int b=0; b<26; b++){
     shiftsinistrachiave[b] = sinistrachiave[b+2];
  }

  printf("\n\n-chiave sinistra con scorrimento a sinistra, bit ruotati: 2      fase:%d\n\t________\n\n\t", f+1);
  int e=0;
  for(int g=0; g<28; g++){ 
     printf("%d", shiftsinistrachiave[g]);
     if(g==6) printf("\n\t");
     if(g==13) printf("\n\t");
     if(g==20) printf("\n\t");
     e++;
  } 
  printf("\n\t________\n\t-%d bit\n\n", e);
  printf("\n\n");
 
}


void shiftPos(int f){


  printf("\n\n___________________________________________\n\n");
  
  shiftdestrachiave[27] = *destrachiave;
  for(int i=0; i<27; i++){
     shiftdestrachiave[i] = destrachiave[i+1];
  }

  printf("\n\n-chiave destra con scorrimento a sinistra, bit ruotati: 1      fase:%d\n\t_______\n\n\t", f+1);
  int c=0;
  for(int i=0; i<28; i++){ 
    printf("%d", shiftdestrachiave[i]);
    if(i==6) printf("\n\t");
    if(i==13) printf("\n\t");
    if(i==20) printf("\n\t");
    c++;
  } 
  printf("\n\t_______\n\t-%d bit\n\n", c);
  printf("\n\n");


    shiftsinistrachiave[27] = *sinistrachiave;
  for(int a=0; a<27; a++){
     shiftsinistrachiave[a] = sinistrachiave[a+1];




  }
  

  printf("\n\n-chiave sinistra con scorrimento a sinistra, bit ruotati: 1      fase:%d\n\t________\n\n\t", f+1);
  int e=0;
  for(int d=0; d<28; d++){ 
     printf("%d", shiftsinistrachiave[d]);
     if(d==6) printf("\n\t");
     if(d==13) printf("\n\t");
     if(d==20) printf("\n\t");
     e++;
  } 
  printf("\n\t________\n\t-%d bit\n\n", e);
  printf("\n\n");
 
 
 
 
 
}      



 


void espanzione_permutazione(int f){
printf("\n\n\n____________________________________________FASE-%d____________________________________________\n\n\n", f+1);
destramessaggio_con_espanzione[0] = destramessaggio[31];
destramessaggio_con_espanzione[1] = destramessaggio[0];
destramessaggio_con_espanzione[2] = destramessaggio[1];
destramessaggio_con_espanzione[3] = destramessaggio[2];
destramessaggio_con_espanzione[4] = destramessaggio[3];
destramessaggio_con_espanzione[5] = destramessaggio[4];
destramessaggio_con_espanzione[6] = destramessaggio[3];
destramessaggio_con_espanzione[7] = destramessaggio[4];
destramessaggio_con_espanzione[8] = destramessaggio[5];
destramessaggio_con_espanzione[9] = destramessaggio[6];
destramessaggio_con_espanzione[10] = destramessaggio[7];
destramessaggio_con_espanzione[11] = destramessaggio[8];
destramessaggio_con_espanzione[12] = destramessaggio[7];
destramessaggio_con_espanzione[13] = destramessaggio[8];
destramessaggio_con_espanzione[14] = destramessaggio[9];
destramessaggio_con_espanzione[15] = destramessaggio[10];
destramessaggio_con_espanzione[16] = destramessaggio[11];
destramessaggio_con_espanzione[17] = destramessaggio[12];
destramessaggio_con_espanzione[18] = destramessaggio[11];
destramessaggio_con_espanzione[19] = destramessaggio[12];
destramessaggio_con_espanzione[20] = destramessaggio[13];
destramessaggio_con_espanzione[21] = destramessaggio[14];
destramessaggio_con_espanzione[22] = destramessaggio[15];
destramessaggio_con_espanzione[23] = destramessaggio[16];
destramessaggio_con_espanzione[24] = destramessaggio[15];
destramessaggio_con_espanzione[25] = destramessaggio[16];
destramessaggio_con_espanzione[26] = destramessaggio[17];
destramessaggio_con_espanzione[27] = destramessaggio[18];
destramessaggio_con_espanzione[28] = destramessaggio[19];
destramessaggio_con_espanzione[29] = destramessaggio[20];
destramessaggio_con_espanzione[30] = destramessaggio[19];
destramessaggio_con_espanzione[31] = destramessaggio[20];
destramessaggio_con_espanzione[32] = destramessaggio[21];
destramessaggio_con_espanzione[33] = destramessaggio[22];
destramessaggio_con_espanzione[34] = destramessaggio[23];
destramessaggio_con_espanzione[35] = destramessaggio[24];
destramessaggio_con_espanzione[36] = destramessaggio[23];
destramessaggio_con_espanzione[37] = destramessaggio[24];
destramessaggio_con_espanzione[38] = destramessaggio[25];
destramessaggio_con_espanzione[39] = destramessaggio[26];
destramessaggio_con_espanzione[40] = destramessaggio[27];
destramessaggio_con_espanzione[41] = destramessaggio[28];
destramessaggio_con_espanzione[42] = destramessaggio[27];
destramessaggio_con_espanzione[43] = destramessaggio[28];
destramessaggio_con_espanzione[44] = destramessaggio[29];
destramessaggio_con_espanzione[45] = destramessaggio[30];
destramessaggio_con_espanzione[46] = destramessaggio[31];
destramessaggio_con_espanzione[47] = destramessaggio[0]; //48


printf("\n\n___________________________________________\n\n");

printf("\n\n-la parte destra del messaggio con la duplicazione di 16 bit:\n\t________\n\n\t");
for(int i=0; i<48; i++){ 
printf("%d", destramessaggio_con_espanzione[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");
if(i==39) printf("\n\t");
} 
printf("\n\t________\n\t-48 bit\n\n");
}







void sinistra_e_destra_chiave(){

printf("\n\n___________________________________________\n\n");
printf("\n\n-la parte sinistra della chiave sarà:\n\t_______\n\n\t");
for(int i=0; i<28; i++){
sinistrachiave[i] = Knewbinary[i]; 
printf("%d", sinistrachiave[i]);
if(i==6) printf("\n\t");
if(i==13) printf("\n\t");
if(i==20) printf("\n\t");
if(i==28) printf("\n\t");

} 
printf("\n\t_______\n\t-28 bit\n\n");


printf("\n\n-la parte destra della chiave sarà:\n\t_______\n\n\t");
for(int i=0; i<28; i++){
destrachiave[i] = Knewbinary[i+28]; 
printf("%d", destrachiave[i]);
if(i==6) printf("\n\t");
if(i==13) printf("\n\t");
if(i==20) printf("\n\t");
if(i==28) printf("\n\t");

} // 1 
printf("\n\t_______\n\t-28 bit\n\n");
}








void sinistra_e_destra_messaggio(){

printf("\n\n___________________________________________\n\n");
printf("\n\n-la parte sinistra del testo in chiaro sarà:\n\t________\n\n\t");
for(int i=0; i<32; i++){
sinistramessaggio[i] = newbinary[i]; 
printf("%d", sinistramessaggio[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");

} // 1 
printf("________\n\t-32 bit\n\n");


printf("\n\n-la parte destra del testo in chiaro sarà:\n\t________\n\n\t");
for(int i=0; i<32; i++){
destramessaggio[i] = newbinary[i+32]; 
printf("%d", destramessaggio[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");

} // 1 
printf("________\n\t-32 bit\n\n");
}












void permuted_Choice_1(){

Knewbinary[0] = Kbinary[56];  // 1 
Knewbinary[1] = Kbinary[48]; // 2
Knewbinary[2] = Kbinary[40];//3
Knewbinary[3] = Kbinary[32];
Knewbinary[4] = Kbinary[24];
Knewbinary[5] = Kbinary[16];
Knewbinary[6] = Kbinary[8];


Knewbinary[7] = Kbinary[0];
Knewbinary[8] = Kbinary[57];
Knewbinary[9] = Kbinary[49];
Knewbinary[10] = Kbinary[41];
Knewbinary[11] = Kbinary[33];
Knewbinary[12] = Kbinary[25];
Knewbinary[13] = Kbinary[17];


Knewbinary[14] = Kbinary[9];
Knewbinary[15] = Kbinary[1];
Knewbinary[16] = Kbinary[58];
Knewbinary[17] = Kbinary[50];
Knewbinary[18] = Kbinary[42];
Knewbinary[19] = Kbinary[34];
Knewbinary[20] = Kbinary[26];


Knewbinary[21] = Kbinary[18];
Knewbinary[22] = Kbinary[10];
Knewbinary[23] = Kbinary[2];
Knewbinary[24] = Kbinary[59];
Knewbinary[25] = Kbinary[51];
Knewbinary[26] = Kbinary[43];
Knewbinary[27] = Kbinary[35]; 


Knewbinary[28] = Kbinary[62];
Knewbinary[29] = Kbinary[54];
Knewbinary[30] = Kbinary[46];
Knewbinary[31] = Kbinary[38];
Knewbinary[32] = Kbinary[30];
Knewbinary[33] = Kbinary[22];
Knewbinary[34] = Kbinary[14];


Knewbinary[35] = Kbinary[6];
Knewbinary[36] = Kbinary[61];
Knewbinary[37] = Kbinary[53];
Knewbinary[38] = Kbinary[45];
Knewbinary[39] = Kbinary[37];
Knewbinary[40] = Kbinary[29];
Knewbinary[41] = Kbinary[21];


Knewbinary[42] = Kbinary[13];
Knewbinary[43] = Kbinary[5];
Knewbinary[44] = Kbinary[60];
Knewbinary[45] = Kbinary[52];
Knewbinary[46] = Kbinary[44];
Knewbinary[47] = Kbinary[36];
Knewbinary[48] = Kbinary[28];


Knewbinary[49] = Kbinary[20];
Knewbinary[50] = Kbinary[12];
Knewbinary[51] = Kbinary[4];
Knewbinary[52] = Kbinary[27];
Knewbinary[53] = Kbinary[19];
Knewbinary[54] = Kbinary[11];
Knewbinary[55] = Kbinary[3]; //56


printf("\n\n___________________________________________\n\n");

printf("\n\n\n-Peruted Choice 1:\n\t_______\n\n\t");
for(int i=0; i<56; i++){
printf("%d", Knewbinary[i]);

if(i==6) printf("\n\t");  if(i==13) printf("\n\t"); if(i==20) printf("\n\t"); if(i==27) printf("\n\t");
if(i==34) printf("\n\t"); if(i==41) printf("\n\t"); if(i==48) printf("\n\t");
}
printf("\n\t_______\n\t-56 bit\n\n");
}






void convertiinbitchiave(){

  char alfabeto[26] = {'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};
  int i, j;

int c=0;
printf("\n\n___________________________________________\n\n");
printf("\n\n\t-CHIAVE: \n\t________\n\n\t");
for (i=0 ; i<(strlen(chiave)+1); i++){

if (chiave[i] == alfabeto[0]){    //lettera  a

*(Kconvertibinary[0]+0)  = 0;
*(Kconvertibinary[0]+1)  = 1;
*(Kconvertibinary[0]+2)  = 1;
*(Kconvertibinary[0]+3)  = 0;
*(Kconvertibinary[0]+4)  = 0;
*(Kconvertibinary[0]+5)  = 0;
*(Kconvertibinary[0]+6)  = 0;
*(Kconvertibinary[0]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[0]+j));  
    Kbinary[c] = *(Kconvertibinary[0]+j);
    c++;
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[1]){    //lettera  b

*(Kconvertibinary[1]+0)  = 0;
*(Kconvertibinary[1]+1)  = 1;
*(Kconvertibinary[1]+2)  = 1;
*(Kconvertibinary[1]+3)  = 0;
*(Kconvertibinary[1]+4)  = 0;
*(Kconvertibinary[1]+5)  = 0;
*(Kconvertibinary[1]+6)  = 1;
*(Kconvertibinary[1]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[1]+j)); 
    Kbinary[c] = *(Kconvertibinary[1]+j);
      c++;  
 }
printf("\n\t");
}




if (chiave[i] == alfabeto[2]){    //lettera  c

*(Kconvertibinary[2]+0)  = 0;
*(Kconvertibinary[2]+1)  = 1;
*(Kconvertibinary[2]+2)  = 1;
*(Kconvertibinary[2]+3)  = 0;
*(Kconvertibinary[2]+4)  = 0;
*(Kconvertibinary[2]+5)  = 0;
*(Kconvertibinary[2]+6)  = 1;
*(Kconvertibinary[2]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[2]+j)); 
     Kbinary[c] = *(Kconvertibinary[2]+j);
      c++;   
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[3]){    //lettera  d

*(Kconvertibinary[3]+0)  = 0;
*(Kconvertibinary[3]+1)  = 1;
*(Kconvertibinary[3]+2)  = 1;
*(Kconvertibinary[3]+3)  = 0;
*(Kconvertibinary[3]+4)  = 0;
*(Kconvertibinary[3]+5)  = 1;
*(Kconvertibinary[3]+6)  = 0;
*(Kconvertibinary[3]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[3]+j)); 
     Kbinary[c] = *(Kconvertibinary[3]+j);
      c++;   
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[4]){    //lettera  e

*(Kconvertibinary[4]+0)  = 0;
*(Kconvertibinary[4]+1)  = 1;
*(Kconvertibinary[4]+2)  = 1;
*(Kconvertibinary[4]+3)  = 0;
*(Kconvertibinary[4]+4)  = 0;
*(Kconvertibinary[4]+5)  = 1;
*(Kconvertibinary[4]+6)  = 0;
*(Kconvertibinary[4]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[4]+j)); 
     Kbinary[c] = *(Kconvertibinary[4]+j);
      c++;   
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[5]){    //lettera  f

*(Kconvertibinary[5]+0)  = 0;
*(Kconvertibinary[5]+1)  = 1;
*(Kconvertibinary[5]+2)  = 1;
*(Kconvertibinary[5]+3)  = 0;
*(Kconvertibinary[5]+4)  = 0;
*(Kconvertibinary[5]+5)  = 1;
*(Kconvertibinary[5]+6)  = 1;
*(Kconvertibinary[5]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[5]+j));
     Kbinary[c] = *(Kconvertibinary[5]+j);   
      c++; 
 }
printf("\n\t");
}

if (chiave[i] == alfabeto[6]){    //lettera  g

*(Kconvertibinary[6]+0)  = 0;
*(Kconvertibinary[6]+1)  = 1;
*(Kconvertibinary[6]+2)  = 1;
*(Kconvertibinary[6]+3)  = 0;
*(Kconvertibinary[6]+4)  = 0;
*(Kconvertibinary[6]+5)  = 1;
*(Kconvertibinary[6]+6)  = 1;
*(Kconvertibinary[6]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[6]+j)); 
     Kbinary[c] = *(Kconvertibinary[6]+j);  
      c++; 
 }
printf("\n\t");
}

if (chiave[i] == alfabeto[7]){    //lettera  h

*(Kconvertibinary[7]+0)  = 0;
*(Kconvertibinary[7]+1)  = 1;
*(Kconvertibinary[7]+2)  = 1;
*(Kconvertibinary[7]+3)  = 0;
*(Kconvertibinary[7]+4)  = 1;
*(Kconvertibinary[7]+5)  = 0;
*(Kconvertibinary[7]+6)  = 0;
*(Kconvertibinary[7]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[7]+j)); 
     Kbinary[c] = *(Kconvertibinary[7]+j);
      c++;   
 }
printf("\n\t");
}

if (chiave[i] == alfabeto[8]){    //lettera  i

*(Kconvertibinary[8]+0)  = 0;
*(Kconvertibinary[8]+1)  = 1;
*(Kconvertibinary[8]+2)  = 1;
*(Kconvertibinary[8]+3)  = 0;
*(Kconvertibinary[8]+4)  = 1;
*(Kconvertibinary[8]+5)  = 0;
*(Kconvertibinary[8]+6)  = 0;
*(Kconvertibinary[8]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[8]+j)); 
     Kbinary[c] = *(Kconvertibinary[8]+j);  
      c++; 
 }
printf("\n\t");
}





if (chiave[i] == alfabeto[9]){    //lettera  j

*(Kconvertibinary[9]+0)  = 0;
*(Kconvertibinary[9]+1)  = 1;
*(Kconvertibinary[9]+2)  = 1;
*(Kconvertibinary[9]+3)  = 0;
*(Kconvertibinary[9]+4)  = 1;
*(Kconvertibinary[9]+5)  = 0;
*(Kconvertibinary[9]+6)  = 1;
*(Kconvertibinary[9]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[9]+j));  
     Kbinary[c] = *(Kconvertibinary[9]+j); 
      c++; 
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[10]){    //lettera  k

*(Kconvertibinary[10]+0)  = 0;
*(Kconvertibinary[10]+1)  = 1;
*(Kconvertibinary[10]+2)  = 1;
*(Kconvertibinary[10]+3)  = 0;
*(Kconvertibinary[10]+4)  = 1;
*(Kconvertibinary[10]+5)  = 0;
*(Kconvertibinary[10]+6)  = 1;
*(Kconvertibinary[10]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[10]+j));  
     Kbinary[c] = *(Kconvertibinary[10]+j); 
      c++; 
 }
printf("\n\t");
}



if (chiave[i] == alfabeto[11]){    //lettera  l

*(Kconvertibinary[11]+0)  = 0;
*(Kconvertibinary[11]+1)  = 1;
*(Kconvertibinary[11]+2)  = 1;
*(Kconvertibinary[11]+3)  = 0;
*(Kconvertibinary[11]+4)  = 1;
*(Kconvertibinary[11]+5)  = 1;
*(Kconvertibinary[11]+6)  = 0;
*(Kconvertibinary[11]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[11]+j)); 
     Kbinary[c] = *(Kconvertibinary[11]+j);
      c++;   
 }
printf("\n\t");
}



if (chiave[i] == alfabeto[12]){    //lettera  m

*(Kconvertibinary[12]+0)  = 0;
*(Kconvertibinary[12]+1)  = 1;
*(Kconvertibinary[12]+2)  = 1;
*(Kconvertibinary[12]+3)  = 0;
*(Kconvertibinary[12]+4)  = 1;
*(Kconvertibinary[12]+5)  = 1;
*(Kconvertibinary[12]+6)  = 0;
*(Kconvertibinary[12]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[12]+j));
     Kbinary[c] = *(Kconvertibinary[12]+j);
      c++;    
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[13]){    //lettera  n

*(Kconvertibinary[13]+0)  = 0;
*(Kconvertibinary[13]+1)  = 1;
*(Kconvertibinary[13]+2)  = 1;
*(Kconvertibinary[13]+3)  = 0;
*(Kconvertibinary[13]+4)  = 1;
*(Kconvertibinary[13]+5)  = 1;
*(Kconvertibinary[13]+6)  = 1;
*(Kconvertibinary[13]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[13]+j));  
     Kbinary[c] = *(Kconvertibinary[13]+j); 
      c++; 
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[14]){    //lettera  o

*(Kconvertibinary[14]+0)  = 0;
*(Kconvertibinary[14]+1)  = 1;
*(Kconvertibinary[14]+2)  = 1;
*(Kconvertibinary[14]+3)  = 0;
*(Kconvertibinary[14]+4)  = 1;
*(Kconvertibinary[14]+5)  = 1;
*(Kconvertibinary[14]+6)  = 1;
*(Kconvertibinary[14]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[14]+j));
     Kbinary[c] = *(Kconvertibinary[14]+j);   
      c++; 
 }
printf("\n\t");
}









if (chiave[i] == alfabeto[15]){    //lettera  p

*(Kconvertibinary[15]+0)  = 0;
*(Kconvertibinary[15]+1)  = 1;
*(Kconvertibinary[15]+2)  = 1;
*(Kconvertibinary[15]+3)  = 1;
*(Kconvertibinary[15]+4)  = 0;
*(Kconvertibinary[15]+5)  = 0;
*(Kconvertibinary[15]+6)  = 0;
*(Kconvertibinary[15]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[15]+j));
     Kbinary[c] = *(Kconvertibinary[15]+j); 
      c++;   
 }
printf("\n\t");
}



if (chiave[i] == alfabeto[16]){    //lettera  q

*(Kconvertibinary[16]+0)  = 0;
*(Kconvertibinary[16]+1)  = 1;
*(Kconvertibinary[16]+2)  = 1;
*(Kconvertibinary[16]+3)  = 1;
*(Kconvertibinary[16]+4)  = 0;
*(Kconvertibinary[16]+5)  = 0;
*(Kconvertibinary[16]+6)  = 0;
*(Kconvertibinary[16]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[16]+j));
     Kbinary[c] = *(Kconvertibinary[16]+j); 
      c++;   
 }
printf("\n\t");
}

//fflush(stdin);

if (chiave[i] == alfabeto[17]){    //lettera  r

*(Kconvertibinary[17]+0)  = 0;//,1,1,1,0,0,1,0;
*(Kconvertibinary[17]+1)  = 1;
*(Kconvertibinary[17]+2)  = 1;
*(Kconvertibinary[17]+3)  = 1;
*(Kconvertibinary[17]+4)  = 0;
*(Kconvertibinary[17]+5)  = 0;
*(Kconvertibinary[17]+6)  = 1;
*(Kconvertibinary[17]+7)  = 0;

for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[17]+j));
     Kbinary[c] = *(Kconvertibinary[17]+j);
      c++;    
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[18]){    //lettera  s

*(Kconvertibinary[18]+0)  = 0;
*(Kconvertibinary[18]+1)  = 1;
*(Kconvertibinary[18]+2)  = 1;
*(Kconvertibinary[18]+3)  = 1;
*(Kconvertibinary[18]+4)  = 0;
*(Kconvertibinary[18]+5)  = 0;
*(Kconvertibinary[18]+6)  = 1;
*(Kconvertibinary[18]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[18]+j));
     Kbinary[c] = *(Kconvertibinary[18]+j);
      c++;    
 }
printf("\n\t");
}





if (chiave[i] == alfabeto[19]){    //lettera  t

*(Kconvertibinary[19]+0)  = 0;
*(Kconvertibinary[19]+1)  = 1;
*(Kconvertibinary[19]+2)  = 1;
*(Kconvertibinary[19]+3)  = 1;
*(Kconvertibinary[19]+4)  = 0;
*(Kconvertibinary[19]+5)  = 1;
*(Kconvertibinary[19]+6)  = 0;
*(Kconvertibinary[19]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[19]+j)); 
     Kbinary[c] = *(Kconvertibinary[19]+j);
      c++;   
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[20]){    //lettera  u

*(Kconvertibinary[20]+0)  = 0;
*(Kconvertibinary[20]+1)  = 1;
*(Kconvertibinary[20]+2)  = 1;
*(Kconvertibinary[20]+3)  = 1;
*(Kconvertibinary[20]+4)  = 0;
*(Kconvertibinary[20]+5)  = 1;
*(Kconvertibinary[20]+6)  = 0;
*(Kconvertibinary[20]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[20]+j)); 
     Kbinary[c] = *(Kconvertibinary[20]+j);
      c++;   
 }
printf("\n\t");
}

if (chiave[i] == alfabeto[21]){    //lettera  v

*(Kconvertibinary[21]+0)  = 0;
*(Kconvertibinary[21]+1)  = 1;
*(Kconvertibinary[21]+2)  = 1;
*(Kconvertibinary[21]+3)  = 1;
*(Kconvertibinary[21]+4)  = 0;
*(Kconvertibinary[21]+5)  = 1;
*(Kconvertibinary[21]+6)  = 1;
*(Kconvertibinary[21]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[21]+j)); 
       Kbinary[c] = *(Kconvertibinary[21]+j);
      c++;   
 }
printf("\n\t");
}

if (chiave[i] == alfabeto[22]){    //lettera  w

*(Kconvertibinary[22]+0)  = 0;
*(Kconvertibinary[22]+1)  = 1;
*(Kconvertibinary[22]+2)  = 1;
*(Kconvertibinary[22]+3)  = 1;
*(Kconvertibinary[22]+4)  = 0;
*(Kconvertibinary[22]+5)  = 1;
*(Kconvertibinary[22]+6)  = 1;
*(Kconvertibinary[22]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[22]+j));
       Kbinary[c] = *(Kconvertibinary[22]+j);
      c++;    
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[23]){    //lettera  x

*(Kconvertibinary[23]+0)  = 0;
*(Kconvertibinary[23]+1)  = 1;
*(Kconvertibinary[23]+2)  = 1;
*(Kconvertibinary[23]+3)  = 1;
*(Kconvertibinary[23]+4)  = 1;
*(Kconvertibinary[23]+5)  = 0;
*(Kconvertibinary[23]+6)  = 0;
*(Kconvertibinary[23]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[23]+j)); 
       Kbinary[c] = *(Kconvertibinary[23]+j); 
      c++;  
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[24]){    //lettera y
   //lettera  e
*(Kconvertibinary[24]+0)  = 0;
*(Kconvertibinary[24]+1)  = 1;
*(Kconvertibinary[24]+2)  = 1;
*(Kconvertibinary[24]+3)  = 1;
*(Kconvertibinary[24]+4)  = 1;
*(Kconvertibinary[24]+5)  = 0;
*(Kconvertibinary[24]+6)  = 0;
*(Kconvertibinary[24]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[24]+j));
     Kbinary[c] = *(Kconvertibinary[24]+j);  
    c++; 
 }
printf("\n\t");
}


if (chiave[i] == alfabeto[25]){    //lettera z
  
*(Kconvertibinary[25]+0)  = 0;
*(Kconvertibinary[25]+1)  = 1;
*(Kconvertibinary[25]+2)  = 1;
*(Kconvertibinary[25]+3)  = 1;
*(Kconvertibinary[25]+4)  = 1;
*(Kconvertibinary[25]+5)  = 0;
*(Kconvertibinary[25]+6)  = 1;
*(Kconvertibinary[25]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(Kconvertibinary[25]+j)); 
     Kbinary[c] = *(Kconvertibinary[25]+j);
     c++;
 }
 printf("\n\t");
 }


 }//for



printf("________\n\t-%d bit\n\n-", c);



 for(j = 0; j < c; j++){
    printf("%d",  Kbinary[j]); 
    
 }

}


/*

void converti_carattere(int pos,char c){ 

	for(int i = 0; i<8; i++){
		*(convertibinary[pos]+i)  = (c | (1 << i) == 0) ? 0 : 1 ; 
	}

}*/




int covertiinbitmessaggio(){

  char alfabeto[26] = {'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'};
  int i, j, h;

int c = 0;

printf("\n\n___________________________________________\n\n");
printf("\n\n\tMessaggio: \n\t________\n\n\t");
for (i=0 ; i<(strlen(messaggio)+1); i++){




if (messaggio[i] == alfabeto[0]){    //lettera  a

*(convertibinary[0]+0)  = 0;
*(convertibinary[0]+1)  = 1;
*(convertibinary[0]+2)  = 1;
*(convertibinary[0]+3)  = 0;
*(convertibinary[0]+4)  = 0;
*(convertibinary[0]+5)  = 0;
*(convertibinary[0]+6)  = 0;
*(convertibinary[0]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[0]+j));  
    binary[c] = *(convertibinary[0]+j);
    c++;
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[1]){    //lettera  b

*(convertibinary[1]+0)  = 0;
*(convertibinary[1]+1)  = 1;
*(convertibinary[1]+2)  = 1;
*(convertibinary[1]+3)  = 0;
*(convertibinary[1]+4)  = 0;
*(convertibinary[1]+5)  = 0;
*(convertibinary[1]+6)  = 1;
*(convertibinary[1]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[1]+j)); 
    binary[c] = *(convertibinary[1]+j);
      c++;  
 }
printf("\n\t");
}




if (messaggio[i] == alfabeto[2]){    //lettera  c

*(convertibinary[2]+0)  = 0;
*(convertibinary[2]+1)  = 1;
*(convertibinary[2]+2)  = 1;
*(convertibinary[2]+3)  = 0;
*(convertibinary[2]+4)  = 0;
*(convertibinary[2]+5)  = 0;
*(convertibinary[2]+6)  = 1;
*(convertibinary[2]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[2]+j)); 
     binary[c] = *(convertibinary[2]+j);
      c++;   
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[3]){    //lettera  d

*(convertibinary[3]+0)  = 0;
*(convertibinary[3]+1)  = 1;
*(convertibinary[3]+2)  = 1;
*(convertibinary[3]+3)  = 0;
*(convertibinary[3]+4)  = 0;
*(convertibinary[3]+5)  = 1;
*(convertibinary[3]+6)  = 0;
*(convertibinary[3]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[3]+j)); 
     binary[c] = *(convertibinary[3]+j);
      c++;   
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[4]){    //lettera  e

*(convertibinary[4]+0)  = 0;
*(convertibinary[4]+1)  = 1;
*(convertibinary[4]+2)  = 1;
*(convertibinary[4]+3)  = 0;
*(convertibinary[4]+4)  = 0;
*(convertibinary[4]+5)  = 1;
*(convertibinary[4]+6)  = 0;
*(convertibinary[4]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[4]+j)); 
     binary[c] = *(convertibinary[4]+j);
      c++;   
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[5]){    //lettera  f

*(convertibinary[5]+0)  = 0;
*(convertibinary[5]+1)  = 1;
*(convertibinary[5]+2)  = 1;
*(convertibinary[5]+3)  = 0;
*(convertibinary[5]+4)  = 0;
*(convertibinary[5]+5)  = 1;
*(convertibinary[5]+6)  = 1;
*(convertibinary[5]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[5]+j));
     binary[c] = *(convertibinary[5]+j);   
      c++; 
 }
printf("\n\t");
}

if (messaggio[i] == alfabeto[6]){    //lettera  g

*(convertibinary[6]+0)  = 0;
*(convertibinary[6]+1)  = 1;
*(convertibinary[6]+2)  = 1;
*(convertibinary[6]+3)  = 0;
*(convertibinary[6]+4)  = 0;
*(convertibinary[6]+5)  = 1;
*(convertibinary[6]+6)  = 1;
*(convertibinary[6]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[6]+j)); 
     binary[c] = *(convertibinary[6]+j);  
      c++; 
 }
printf("\n\t");
}

if (messaggio[i] == alfabeto[7]){    //lettera  h

*(convertibinary[7]+0)  = 0;
*(convertibinary[7]+1)  = 1;
*(convertibinary[7]+2)  = 1;
*(convertibinary[7]+3)  = 0;
*(convertibinary[7]+4)  = 1;
*(convertibinary[7]+5)  = 0;
*(convertibinary[7]+6)  = 0;
*(convertibinary[7]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[7]+j)); 
     binary[c] = *(convertibinary[7]+j);
      c++;   
 }
printf("\n\t");
}

if (messaggio[i] == alfabeto[8]){    //lettera  i

*(convertibinary[8]+0)  = 0;
*(convertibinary[8]+1)  = 1;
*(convertibinary[8]+2)  = 1;
*(convertibinary[8]+3)  = 0;
*(convertibinary[8]+4)  = 1;
*(convertibinary[8]+5)  = 0;
*(convertibinary[8]+6)  = 0;
*(convertibinary[8]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[8]+j)); 
     binary[c] = *(convertibinary[8]+j);  
      c++; 
 }
printf("\n\t");
}





if (messaggio[i] == alfabeto[9]){    //lettera  j

*(convertibinary[9]+0)  = 0;
*(convertibinary[9]+1)  = 1;
*(convertibinary[9]+2)  = 1;
*(convertibinary[9]+3)  = 0;
*(convertibinary[9]+4)  = 1;
*(convertibinary[9]+5)  = 0;
*(convertibinary[9]+6)  = 1;
*(convertibinary[9]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[9]+j));  
     binary[c] = *(convertibinary[9]+j); 
      c++; 
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[10]){    //lettera  k

*(convertibinary[10]+0)  = 0;
*(convertibinary[10]+1)  = 1;
*(convertibinary[10]+2)  = 1;
*(convertibinary[10]+3)  = 0;
*(convertibinary[10]+4)  = 1;
*(convertibinary[10]+5)  = 0;
*(convertibinary[10]+6)  = 1;
*(convertibinary[10]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[10]+j));  
     binary[c] = *(convertibinary[10]+j); 
      c++; 
 }
printf("\n\t");
}



if (messaggio[i] == alfabeto[11]){    //lettera  l

*(convertibinary[11]+0)  = 0;
*(convertibinary[11]+1)  = 1;
*(convertibinary[11]+2)  = 1;
*(convertibinary[11]+3)  = 0;
*(convertibinary[11]+4)  = 1;
*(convertibinary[11]+5)  = 1;
*(convertibinary[11]+6)  = 0;
*(convertibinary[11]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[11]+j)); 
     binary[c] = *(convertibinary[11]+j);
      c++;   
 }
printf("\n\t");
}



if (messaggio[i] == alfabeto[12]){    //lettera  m

*(convertibinary[12]+0)  = 0;
*(convertibinary[12]+1)  = 1;
*(convertibinary[12]+2)  = 1;
*(convertibinary[12]+3)  = 0;
*(convertibinary[12]+4)  = 1;
*(convertibinary[12]+5)  = 1;
*(convertibinary[12]+6)  = 0;
*(convertibinary[12]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[12]+j));
     binary[c] = *(convertibinary[12]+j);
      c++;    
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[13]){    //lettera  n

*(convertibinary[13]+0)  = 0;
*(convertibinary[13]+1)  = 1;
*(convertibinary[13]+2)  = 1;
*(convertibinary[13]+3)  = 0;
*(convertibinary[13]+4)  = 1;
*(convertibinary[13]+5)  = 1;
*(convertibinary[13]+6)  = 1;
*(convertibinary[13]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[13]+j)); 
     
     binary[c] = *(convertibinary[13]+j); 
     
      c++; 
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[14]){    //lettera  o

*(convertibinary[14]+0)  = 0;
*(convertibinary[14]+1)  = 1;
*(convertibinary[14]+2)  = 1;
*(convertibinary[14]+3)  = 0;
*(convertibinary[14]+4)  = 1;
*(convertibinary[14]+5)  = 1;
*(convertibinary[14]+6)  = 1;
*(convertibinary[14]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[14]+j));
     binary[c] = *(convertibinary[14]+j);   
      c++; 
 }
printf("\n\t");
}









if (messaggio[i] == alfabeto[15]){    //lettera  p

*(convertibinary[15]+0)  = 0;
*(convertibinary[15]+1)  = 1;
*(convertibinary[15]+2)  = 1;
*(convertibinary[15]+3)  = 1;
*(convertibinary[15]+4)  = 0;
*(convertibinary[15]+5)  = 0;
*(convertibinary[15]+6)  = 0;
*(convertibinary[15]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[15]+j));
     binary[c] = *(convertibinary[15]+j); 
      c++;   
 }
printf("\n\t");
}



if (messaggio[i] == alfabeto[16]){    //lettera  q

*(convertibinary[16]+0)  = 0;
*(convertibinary[16]+1)  = 1;
*(convertibinary[16]+2)  = 1;
*(convertibinary[16]+3)  = 1;
*(convertibinary[16]+4)  = 0;
*(convertibinary[16]+5)  = 0;
*(convertibinary[16]+6)  = 0;
*(convertibinary[16]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[16]+j));
     binary[c] = *(convertibinary[16]+j); 
      c++;   
 }
printf("\n\t");
}
fflush(stdin);
if (messaggio[i] == alfabeto[17]){    //lettera  r

*(convertibinary[17]+0)  = 0;//,1,1,1,0,0,1,0;
*(convertibinary[17]+1)  = 1;
*(convertibinary[17]+2)  = 1;
*(convertibinary[17]+3)  = 1;
*(convertibinary[17]+4)  = 0;
*(convertibinary[17]+5)  = 0;
*(convertibinary[17]+6)  = 1;
*(convertibinary[17]+7)  = 0;

for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[17]+j));
     binary[c] = *(convertibinary[17]+j);
      c++;    
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[18]){    //lettera  s

*(convertibinary[18]+0)  = 0;
*(convertibinary[18]+1)  = 1;
*(convertibinary[18]+2)  = 1;
*(convertibinary[18]+3)  = 1;
*(convertibinary[18]+4)  = 0;
*(convertibinary[18]+5)  = 0;
*(convertibinary[18]+6)  = 1;
*(convertibinary[18]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[18]+j));
     binary[c] = *(convertibinary[18]+j);
      c++;    
 }
printf("\n\t");
}





if (messaggio[i] == alfabeto[19]){    //lettera  t

*(convertibinary[19]+0)  = 0;
*(convertibinary[19]+1)  = 1;
*(convertibinary[19]+2)  = 1;
*(convertibinary[19]+3)  = 1;
*(convertibinary[19]+4)  = 0;
*(convertibinary[19]+5)  = 1;
*(convertibinary[19]+6)  = 0;
*(convertibinary[19]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[19]+j)); 
     binary[c] = *(convertibinary[19]+j);
      c++;   
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[20]){    //lettera  u

*(convertibinary[20]+0)  = 0;
*(convertibinary[20]+1)  = 1;
*(convertibinary[20]+2)  = 1;
*(convertibinary[20]+3)  = 1;
*(convertibinary[20]+4)  = 0;
*(convertibinary[20]+5)  = 1;
*(convertibinary[20]+6)  = 0;
*(convertibinary[20]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[20]+j)); 
     binary[c] = *(convertibinary[20]+j);
      c++;   
 }
printf("\n\t");
}

if (messaggio[i] == alfabeto[21]){    //lettera  v

*(convertibinary[21]+0)  = 0;
*(convertibinary[21]+1)  = 1;
*(convertibinary[21]+2)  = 1;
*(convertibinary[21]+3)  = 1;
*(convertibinary[21]+4)  = 0;
*(convertibinary[21]+5)  = 1;
*(convertibinary[21]+6)  = 1;
*(convertibinary[21]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[21]+j)); 
       binary[c] = *(convertibinary[21]+j);
      c++;   
 }
printf("\n\t");
}

if (messaggio[i] == alfabeto[22]){    //lettera  w

*(convertibinary[22]+0)  = 0;
*(convertibinary[22]+1)  = 1;
*(convertibinary[22]+2)  = 1;
*(convertibinary[22]+3)  = 1;
*(convertibinary[22]+4)  = 0;
*(convertibinary[22]+5)  = 1;
*(convertibinary[22]+6)  = 1;
*(convertibinary[22]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[22]+j));
       binary[c] = *(convertibinary[22]+j);
      c++;    
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[23]){    //lettera  x

*(convertibinary[23]+0)  = 0;
*(convertibinary[23]+1)  = 1;
*(convertibinary[23]+2)  = 1;
*(convertibinary[23]+3)  = 1;
*(convertibinary[23]+4)  = 1;
*(convertibinary[23]+5)  = 0;
*(convertibinary[23]+6)  = 0;
*(convertibinary[23]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[23]+j)); 
       binary[c] = *(convertibinary[23]+j); 
      c++;  
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[24]){    //lettera y
   //lettera  e
*(convertibinary[24]+0)  = 0;
*(convertibinary[24]+1)  = 1;
*(convertibinary[24]+2)  = 1;
*(convertibinary[24]+3)  = 1;
*(convertibinary[24]+4)  = 1;
*(convertibinary[24]+5)  = 0;
*(convertibinary[24]+6)  = 0;
*(convertibinary[24]+7)  = 1;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[24]+j));
       binary[c] = *(convertibinary[24]+j);  
    c++; 
 }
printf("\n\t");
}


if (messaggio[i] == alfabeto[25]){    //lettera z
  
*(convertibinary[25]+0)  = 0;
*(convertibinary[25]+1)  = 1;
*(convertibinary[25]+2)  = 1;
*(convertibinary[25]+3)  = 1;
*(convertibinary[25]+4)  = 1;
*(convertibinary[25]+5)  = 0;
*(convertibinary[25]+6)  = 1;
*(convertibinary[25]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[25]+j)); 
       binary[c] = *(convertibinary[25]+j);
       c++;
 }
 printf("\n\t");
 }
 /*
 if (messaggio[i] == ' '){    // spazio = 1 0 1 0 1 0 1 0 

*(convertibinary[26]+0)  = 1;
*(convertibinary[0]+1)  = 0;
*(convertibinary[0]+2)  = 1;
*(convertibinary[0]+3)  = 0;
*(convertibinary[0]+4)  = 1;
*(convertibinary[0]+5)  = 0;
*(convertibinary[0]+6)  = 1;
*(convertibinary[0]+7)  = 0;

 for(j = 0; j < 8; j++){
    printf("%d", *(convertibinary[0]+j));  
    binary[c] = *(convertibinary[0]+j);
    c++;
 }
printf("\n\t");
}*/
 }
 
printf("________\n\t-%d bit\n", c);

 for(int d = 0; d <c ; d++){
    printf("%d", binary[d]);  
    
 }
 
//if(c > 64){ for(int i =0; i < 64; i++) { messaggio_successivo[i] = binary[i+64];  } }
//(c > 128){ for(int i =0; i < 64; i++) { messaggio_successivo[i] = binary[i+128];  } }
 
 
return c ;
}





void inseriscimessaggio(){
    printf("-Inserire il messaggio da cifrare.\n-Immettere solo caratteri alfabetici minuscoli\n\n\n\t-messaggio: ");
    leggi_parola("messaggio", messaggio, 100000, 0);
    
    
    printf("\n\n");
}





int inseriscimessaggio_d(){
   FILE *fd;
   int g=0;
  fd=fopen("intero.txt", "r");
  if(fd == NULL){
    printf("\n-ERRORE: file intero.txt non trovato.\n-Lancia il programma dalla cartella che contiene intero.txt.\n");
    return -1;
  }
  long n = 0;
  int ch;
  while((ch = fgetc(fd)) != EOF && n < 64000000 - 1){   //tiene solo gli 0 e gli 1 (ignora spazi e a capo)
    if(ch == '0' || ch == '1'){ messaggio_d[n] = (char)ch; n++; }
  }
  messaggio_d[n] = '\0';
  fclose(fd);

  if(n == 0 || n % 64 != 0){
    printf("\n-ERRORE: intero.txt contiene %ld bit, ma il testo cifrato deve essere un multiplo di 64 bit.\n", n);
    printf("-Cifra prima un messaggio (scelta 1): il testo cifrato viene salvato automaticamente in intero.txt.\n");
    return -1;
  }

  printf("-Messaggio letto da file  %s\n", messaggio_d);
  
  printf("\n\n");  
  
  long b = strlen(messaggio_d);

  printf("\n\t________\n\t");
 // for(int j=0; j<; j++){
  for(int i=0; i<b; i++){ printf("%c", messaggio_d[i]); 
  g++;
  if(g==8){ printf("\n\t"); g =0;}
 
 }
printf("\n\t________\n\t-%ld bit\n\n", b);  
  return b;
}




void permutazioneiniziale_cbc(int a){
int cnt = a;
int pos = 64*cnt;
                            //pos = blocco su cui lavorare

newbinary[0] = testo_xor_testo_successivo[57];// 1     //58  ecc..
newbinary[1] = testo_xor_testo_successivo[49]; 
newbinary[2] = testo_xor_testo_successivo[41];
newbinary[3] = testo_xor_testo_successivo[33];
newbinary[4] = testo_xor_testo_successivo[25];
newbinary[5] = testo_xor_testo_successivo[17];
newbinary[6] = testo_xor_testo_successivo[9 ];
newbinary[7] = testo_xor_testo_successivo[1 ];  //8

newbinary[8]  = testo_xor_testo_successivo[59];
newbinary[9]  = testo_xor_testo_successivo[51];
newbinary[10] = testo_xor_testo_successivo[43];
newbinary[11] = testo_xor_testo_successivo[35];
newbinary[12] = testo_xor_testo_successivo[27];
newbinary[13] = testo_xor_testo_successivo[19];
newbinary[14] = testo_xor_testo_successivo[11];
newbinary[15] = testo_xor_testo_successivo[3 ]; //16

newbinary[16] = testo_xor_testo_successivo[61];
newbinary[17] = testo_xor_testo_successivo[53];
newbinary[18] = testo_xor_testo_successivo[45];
newbinary[19] = testo_xor_testo_successivo[37];
newbinary[20] = testo_xor_testo_successivo[29];
newbinary[21] = testo_xor_testo_successivo[21];
newbinary[22] = testo_xor_testo_successivo[13];
newbinary[23] = testo_xor_testo_successivo[5 ]; //26

newbinary[24] = testo_xor_testo_successivo[63];
newbinary[25] = testo_xor_testo_successivo[55];
newbinary[26] = testo_xor_testo_successivo[47];
newbinary[27] = testo_xor_testo_successivo[39];
newbinary[28] = testo_xor_testo_successivo[31];
newbinary[29] = testo_xor_testo_successivo[23];
newbinary[30] = testo_xor_testo_successivo[15]; 
newbinary[31] = testo_xor_testo_successivo[7 ]; //32

newbinary[32] = testo_xor_testo_successivo[56];
newbinary[33] = testo_xor_testo_successivo[48];
newbinary[34] = testo_xor_testo_successivo[40];
newbinary[35] = testo_xor_testo_successivo[32];
newbinary[36] = testo_xor_testo_successivo[24];
newbinary[37] = testo_xor_testo_successivo[16];
newbinary[38] = testo_xor_testo_successivo[8 ];
newbinary[39] = testo_xor_testo_successivo[0 ]; //40

newbinary[40] = testo_xor_testo_successivo[58];
newbinary[41] = testo_xor_testo_successivo[50];
newbinary[42] = testo_xor_testo_successivo[42];
newbinary[43] = testo_xor_testo_successivo[34];
newbinary[44] = testo_xor_testo_successivo[26];
newbinary[45] = testo_xor_testo_successivo[18];
newbinary[46] = testo_xor_testo_successivo[10];
newbinary[47] = testo_xor_testo_successivo[2 ]; //48

newbinary[48] = testo_xor_testo_successivo[60];
newbinary[49] = testo_xor_testo_successivo[52];
newbinary[50] = testo_xor_testo_successivo[44];
newbinary[51] = testo_xor_testo_successivo[36];
newbinary[52] = testo_xor_testo_successivo[28];
newbinary[53] = testo_xor_testo_successivo[20];
newbinary[54] = testo_xor_testo_successivo[12];
newbinary[55] = testo_xor_testo_successivo[4 ]; //56

newbinary[56] = testo_xor_testo_successivo[62];
newbinary[57] = testo_xor_testo_successivo[54];
newbinary[58] = testo_xor_testo_successivo[46];
newbinary[59] = testo_xor_testo_successivo[38];
newbinary[60] = testo_xor_testo_successivo[30];
newbinary[61] = testo_xor_testo_successivo[22];
newbinary[62] = testo_xor_testo_successivo[14];
newbinary[63] = testo_xor_testo_successivo[6 ]; //64
printf("\n\n___________________________________________\n\n");
printf("\n\n\n-permutazione iniziale:\n\t________\n\n\t");
for(int i=0; i<64; i++){
printf("%d", newbinary[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");
if(i==39) printf("\n\t");
if(i==47) printf("\n\t");
if(i==55) printf("\n\t");
}
printf("\n\t________\n\t-64 bit\n\n");
}








void permutazioneiniziale(){
newbinary[0] = binary[57];  // 1   //58
newbinary[1] = binary[49]; 
newbinary[2] = binary[41];
newbinary[3] = binary[33];
newbinary[4] = binary[25];
newbinary[5] = binary[17];
newbinary[6] = binary[9];
newbinary[7] = binary[1];  //8

newbinary[8] = binary[59];
newbinary[9] = binary[51];
newbinary[10] = binary[43];
newbinary[11] = binary[35];
newbinary[12] = binary[27];
newbinary[13] = binary[19];
newbinary[14] = binary[11];
newbinary[15] = binary[3]; //16

newbinary[16] = binary[61];
newbinary[17] = binary[53];
newbinary[18] = binary[45];
newbinary[19] = binary[37];
newbinary[20] = binary[29];
newbinary[21] = binary[21];
newbinary[22] = binary[13];
newbinary[23] = binary[5]; //26

newbinary[24] = binary[63];
newbinary[25] = binary[55];
newbinary[26] = binary[47];
newbinary[27] = binary[39];
newbinary[28] = binary[31];
newbinary[29] = binary[23];
newbinary[30] = binary[15]; 
newbinary[31] = binary[7]; //32

newbinary[32] = binary[56];
newbinary[33] = binary[48];
newbinary[34] = binary[40];
newbinary[35] = binary[32];
newbinary[36] = binary[24];
newbinary[37] = binary[16];
newbinary[38] = binary[8];
newbinary[39] = binary[0]; //40

newbinary[40] = binary[58];
newbinary[41] = binary[50];
newbinary[42] = binary[42];
newbinary[43] = binary[34];
newbinary[44] = binary[26];
newbinary[45] = binary[18];
newbinary[46] = binary[10];
newbinary[47] = binary[2]; //48

newbinary[48] = binary[60];
newbinary[49] = binary[52];
newbinary[50] = binary[44];
newbinary[51] = binary[36];
newbinary[52] = binary[28];
newbinary[53] = binary[20];
newbinary[54] = binary[12];
newbinary[55] = binary[4]; //56

newbinary[56] = binary[62];
newbinary[57] = binary[54];
newbinary[58] = binary[46];
newbinary[59] = binary[38];
newbinary[60] = binary[30];
newbinary[61] = binary[22];
newbinary[62] = binary[14];
newbinary[63] = binary[6]; //64
printf("\n\n___________________________________________\n\n");
printf("\n\n\n-permutazione iniziale:\n\t________\n\n\t");
for(int i=0; i<64; i++){
printf("%d", newbinary[i]);
if(i==7) printf("\n\t");
if(i==15) printf("\n\t");
if(i==23) printf("\n\t");
if(i==31) printf("\n\t");
if(i==39) printf("\n\t");
if(i==47) printf("\n\t");
if(i==55) printf("\n\t");
}
printf("\n\t________\n\t-64 bit\n\n");
}






int cifrareodecifrare(){
   int n;
   printf("\n==================================================================\n");
   printf("\n\t-Premere 1 per CIFRARE\n\t-Premere 2 per DECIFRARE\n\t-Premere 3 per USCIRE\n\n\t\t-");
   while(scanf("%d", &n) != 1 || n < 1 || n > 3){
     if(feof(stdin)) exit(0);
     int ch; while((ch = getchar()) != '\n' && ch != EOF);
     printf("\n\t-Scelta non valida, premere 1, 2 o 3: ");
   }
   return n;
}





void inseriscichiave() {
    printf("-Inserisci la chiave (8 lettere minuscole).\n\n\t-Chiave: ");
    leggi_parola("chiave", chiave, 8, 1);
}








/* ---------------- funzioni di supporto ---------------- */

//legge una parola da tastiera e controlla che contenga solo lettere minuscole a-z.
//se lunghezza_esatta = 1 la parola deve avere esattamente maxlen lettere, altrimenti da 1 a maxlen.
void leggi_parola(const char* nome, char* dest, int maxlen, int lunghezza_esatta){
  char buffer[100001];
  while(1){
    if(scanf("%100000s", buffer) != 1){ printf("\n-ERRORE: input terminato.\n"); exit(1); }
    int len = strlen(buffer);
    int valida = len > 0 && len <= maxlen && (!lunghezza_esatta || len == maxlen);
    for(int i=0; i<len && valida; i++){ if(buffer[i] < 'a' || buffer[i] > 'z') valida = 0; }
    if(valida){ strcpy(dest, buffer); return; }
    if(lunghezza_esatta) printf("\n\t-ERRORE: servono esattamente %d lettere minuscole (a-z). Riprova.\n\t-%s: ", maxlen, nome);
    else                 printf("\n\t-ERRORE: usare solo lettere minuscole (a-z), senza spazi. Riprova.\n\t-%s: ", nome);
  }
}


//stampa il testo cifrato completo e lo salva in intero.txt, pronto per la decifratura.
void salva_testo_cifrato(int nblocchi){
  FILE *fd = fopen("intero.txt", "w");
  printf("\n\n==================================================================\n");
  printf("  TESTO CIFRATO (%d %s, %d bit):\n\n", nblocchi, nblocchi == 1 ? "blocco" : "blocchi", nblocchi*64);
  for(int i=0; i<nblocchi*64; i++){
    printf("%d", testo_cifrato[i]);
    if(fd != NULL) fprintf(fd, "%d", testo_cifrato[i]);
  }
  printf("\n\n");
  if(fd != NULL){
    fprintf(fd, "\n");
    fclose(fd);
    printf("  Salvato in intero.txt: per decifrarlo scegli 2 dal menu.\n");
  } else {
    printf("  ATTENZIONE: impossibile scrivere intero.txt.\n");
  }
  printf("==================================================================\n\n");
}


//ricostruisce e stampa l'intero messaggio decifrato (i bit a 0 di riempimento vengono ignorati).
void stampa_messaggio_decifrato(int nblocchi){
  printf("\n\n==================================================================\n");
  printf("  MESSAGGIO DECIFRATO: ");
  int non_lettere = 0;
  for(int i=0; i<nblocchi*64; i+=8){
    int v = 0;
    for(int k=0; k<8; k++){ v = v*2 + testo_decifrato_blocchi[i+k]; }
    if(v >= 'a' && v <= 'z') printf("%c", v);
    else if(v != 0)          { printf("?"); non_lettere++; }
  }
  printf("\n");
  if(non_lettere > 0) printf("\n  ATTENZIONE: il risultato non e' testo valido: chiave o vettore sbagliati,\n  oppure intero.txt non contiene il testo cifrato giusto.\n");
  printf("==================================================================\n\n");
}



//libera i buffer grandi allocati dall'operazione precedente (il programma ora puo' eseguire piu' operazioni di seguito)
void libera_memoria(){
  if(messaggio != NULL){ free(messaggio); messaggio = NULL; }
  if(binary != NULL){ free(binary); binary = NULL; }
  if(testo_xor_IV != NULL){ free(testo_xor_IV); testo_xor_IV = NULL; }
  if(testo_decifrato_blocchi != NULL){ free(testo_decifrato_blocchi); testo_decifrato_blocchi = NULL; }
  if(messaggio_d != NULL){ free(messaggio_d); messaggio_d = NULL; }
  if(testo_cifrato != NULL){ free(testo_cifrato); testo_cifrato = NULL; }
}


//menu principale: dopo ogni cifratura o decifratura si torna qui, finche' non si sceglie 3.
int main(){
  while(1){
    int risp = cifrareodecifrare();
    if(risp == 3){ printf("\n-Arrivederci.\n"); return 0; }
    esegui_operazione(risp);
  }
}
