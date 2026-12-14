#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ============================================================
   PARTE DEPENDIENTE DEL SISTEMA OPERATIVO
   _WIN32 lo define automaticamente cualquier compilador de Windows
   (MinGW, Visual Studio...). Si no esta definido, es Linux/macOS.
   ============================================================ */
#ifdef _WIN32

#include <conio.h>
#include <windows.h>
#include <io.h>

#define VACIO 219         // BLOQUE RELLENO EN LA CONSOLA DE WINDOWS (CP437)

int HayTerminal(void){ return _isatty(_fileno(stdin)); }
void ConfigurarConsola(void){ system("mode con: cols=80 lines=40"); system("COLOR 02"); }
void LimpiarPantalla(void){ system("cls"); }
void Esperar(int segundos){ Sleep(segundos*1000); }
void Salir(int codigo){ exit(codigo); }
int LeerTecla(void){ return _getch(); }

#else  // LINUX / MACOS

#include <unistd.h>
#include <termios.h>

#define VACIO '.'         // EL 219 NO ES UN CARACTER VALIDO EN UTF-8

int HayTerminal(void){ return isatty(0); }
void ConfigurarConsola(void){ printf("\033[32m"); }            // COLOR VERDE
void LimpiarPantalla(void){ printf("\033[2J\033[H"); fflush(stdout); }
void Esperar(int segundos){ fflush(stdout); sleep(segundos); }

// SALE DEL PROGRAMA RESTAURANDO EL COLOR DE LA TERMINAL
void Salir(int codigo){
    printf("\033[0m\n");
    exit(codigo);
}

// ALTERNATIVA A getch() DE conio.h: LEE UNA TECLA SIN ESPERAR AL ENTER
int LeerTecla(void) {
    struct termios oldattr, newattr;
    int ch;
    fflush(stdout);
    if (tcgetattr(0, &oldattr) != 0)   // SIN TERMINAL: LECTURA NORMAL
        ch = getchar();
    else{
        newattr = oldattr;
        newattr.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(0, TCSANOW, &newattr);
        ch = getchar();
        tcsetattr(0, TCSANOW, &oldattr);
    }
    if (ch == EOF)                      // NO HAY MAS ENTRADA: SALIR EN VEZ DE REPETIR EL BUCLE
        Salir(0);
    return ch;
}

#endif
/* ============================================================ */

void Jugar(char , char);
void Dibujar(unsigned char Tablero[][4]);
int Comprobar(unsigned char Tablero[][4]);
void Maquina(int *,int *,unsigned char Tablero[][4],char);
int Movimientos(unsigned char Tablero[][4], int mov[9][2]);
int Minimax(unsigned char Tablero[][4], int , int *, int *,int);

int main(){
	if (!HayTerminal()){  // SIN TERMINAL (P. EJ. DOBLE CLIC EN LINUX) NO SE PUEDE JUGAR
		fprintf(stderr, "Este juego hay que ejecutarlo desde una terminal.\n");
		return 1;
	}
	srand(time(NULL));
	char opcion;
	char IA='1';
	int jugar=0;
	do{
	    ConfigurarConsola();
	    LimpiarPantalla();
	    for(int i=0;i<8;i++){printf("\n");}
	    for(int i=0;i<6;i++){printf("\t");}
	    printf("TRES EN RAYA\n\n");
	    for(int i=0;i<5;i++){printf("\t");}
	    printf("Presione una tecla para empezar...\n\n\n\n");
	    for(int i=0;i<5;i++){printf("\t");}
		printf("1 - UN JUGADOR |  2 - MULTIJUGADOR\n\n");
	    for(int i=0;i<6;i++){printf("\t");}
		printf("  0 - SALIR\n\n\n");
	    opcion=LeerTecla();
	    if (opcion=='0')
	        jugar=1;
		if (opcion=='1'){
			for(int i=0;i<5;i++){printf("\t");}
	    	printf("NIVEL DE LA IA:\n\n");
		    for(int i=0;i<5;i++){printf("\t");}
	    	printf("1 - FACIL (RANDOM)\n");
			for(int i=0;i<5;i++){printf("\t");}
	    	printf("2 - DIFICIL (MINIMAX)");
			do{  // SOLO SE ACEPTA 1 O 2 (CON OTRA TECLA f Y c QUEDABAN SIN VALOR)
				IA=LeerTecla();
			}while(IA!='1' && IA!='2');
		}

	    if(opcion=='1' || opcion=='2'){
	        Jugar(opcion,IA);
	        LeerTecla();
	    }
    }while(!jugar);

	Salir(0);
	return 0;
}

void Jugar(char opcion, char IA){
	
	unsigned char Tablero[3][4]={{VACIO,VACIO,VACIO,'\0'},{VACIO,VACIO,VACIO,'\0'},{VACIO,VACIO,VACIO,'\0'}};
	int f,c,n=0,error,ganar=0,ch;
	while(n<10){
        
		LimpiarPantalla();
        ganar=Comprobar(Tablero);
	    for(int i=0;i<6;i++){printf("\t");}

	    if(opcion=='1')
	    	printf("MODO UN JUGADOR");
	    else
		    printf("MODO MULTIJUGADOR");


	    printf("                              |SALIR: 0 0|\n\n");
	    for(int i=0;i<5;i++){printf("\t");}
		printf("ESCRIBE LAS COORDENADAS DE TU TIRADA\n\n");
	    for(int i=0;i<6;i++){printf("\t");}
	    printf("FILAS X COLUMNAS");
	    for(int i=0;i<6;i++){printf("\n");}
	    Dibujar(Tablero);
	    if(ganar==1)//has ganado
	    	n=9;
	    printf("\n");

	    if(n!=9){//se suceden las rondas
	    	if(n%2==0 && opcion=='1'){
				for(int i=0;i<6;i++){printf("\t");}
				printf(" TURNO DE LA MAQUINA\n");
	    		Maquina(&f,&c,Tablero,IA);
	    		Esperar(2);
	    	}

	    	else{

		        do{
		        	for(int i=0;i<6;i++){printf("\t");}
				    printf("   COORDENADAS:");
				    error=scanf("%i%i",&f,&c);//Hay que dejar espacio en blanco
					//error vale 0,1 y 2 dependiendo de cuantos numeros haya leido correctamente
				    if(error==EOF)//no hay mas entrada: salir
				    	Salir(0);
				    while((ch=getchar())!='\n' && ch!=EOF);//limpiar el buffer

				}while(error!=2 || f<0 || c<0 || f>3 || c>3 || (f && c && Tablero[f-1][c-1]!=VACIO));
				/*Si sel scanf da error por formato incorrecto,
				si los numeros no estan entre o y 3 o si la casilla 
				esta ocupada vuelve a pedir coordenadas*/
			}

			if(!f && !c)
				n=8;
			else if(n%2==0)
			    Tablero[f-1][c-1]=45;
			else
			    Tablero[f-1][c-1]=47;
	    }
	    else{ //Se acaba la partida
	    	for(int i=0;i<5;i++){printf("\t");}
	    		
	    	if(ganar==1 && Tablero[f-1][c-1]==45){
	    	    if(opcion=='1') 
	    	        printf(" SE ACABO EL JUEGO: GANA LA MAQUINA!");
	    	    else
	    	    	printf("   SE ACABO EL JUEGO: GANA EL J1!");
	    	}

	    	else if(ganar==1 && Tablero[f-1][c-1]==47){
	    	    if(opcion=='1') 
	    	        printf(" SE ACABO EL JUEGO: GANA EL JUGADOR!");
	    	    else
	    	    	printf("   SE ACABO EL JUEGO: GANA EL J2!");
	    	}
	    	else
	    		printf("   SE ACABO EL JUEGO: EMPATE!");

	    }
        
		n++;
    }
}

void Dibujar(unsigned char Tablero[][4]){
	for(int i=0;i<3;i++){
		for(int i=0;i<5;i++){printf("\t");}

		for (int j=0;j<3;j++)
			printf("%c%c\t\t",Tablero[i][j],Tablero[i][j]);
	
		printf("\n\n\n\n");
	}

}

int Comprobar(unsigned char Tablero[][4]){
	char UNO[4]={47,47,47,'\0'};
	char DOS[4]={45,45,45,'\0'};
	int n=0,i=0; 
	/*n puede ser:
	0 ->seguir jugando
	1 -> ya hay un ganador*/

	while(i<3 && !n){ //horizontal

        if (!strcmp(Tablero[i],UNO) || !strcmp(Tablero[i],DOS))
        	n=1;
        i++;
    }
    i=0;

    while(i<3 && !n){ //horizontal
    	char VERTICAL[4]={Tablero[0][i],Tablero[1][i],Tablero[2][i],'\0'};

        if (!strcmp(VERTICAL,UNO) || !strcmp(VERTICAL,DOS))
        	n=1;
        i++;
    }
    
    if(!n){ //Diaginal
    	char Diagonal1[4]={Tablero[0][0],Tablero[1][1],Tablero[2][2],'\0'};
    	char Diagonal2[4]={Tablero[0][2],Tablero[1][1],Tablero[2][0],'\0'};

        if (!strcmp(Diagonal1,UNO) || !strcmp(Diagonal1,DOS))
        	n=1;
        if (!strcmp(Diagonal2,UNO) || !strcmp(Diagonal2,DOS))
        	n=1;

    }

	return n;
}

int Movimientos(unsigned char Tablero[][4], int mov[9][2]){
	int k=0;
	for (int i=0; i<3; i++){
		for (int j=0; j<3; j++){
			if (Tablero[i][j]==VACIO){
				mov[k][0]=i;
				mov[k][1]=j;
				k++;
			}
		}
	}
	return k;  // retorna cuántos movimientos hay
}

void Maquina(int *f,int *c,unsigned char Tablero[][4],char IA){

	switch (IA){

		case '1':{//random
			int n=0;
			while(!n){
				*f=rand()%3+1;*c=rand()%3+1;//crea numeros del 1 al 3 para filas y columnas

				if(Tablero[*f-1][*c-1]!=47 && Tablero[*f-1][*c-1]!=45)//el 219 no funcion, el bucle se raya
					n=1;
			}

			break;
		}
		
		case '2':{//minimax
			Minimax(Tablero,1,f,c,0);
			break;
		}
		
		default:
			break;
	}
}

int Minimax(unsigned char Tablero[][4], int turno, int *f, int *c, int profundidad){

    int evaluacion = Comprobar(Tablero);
    int mov[9][2];
    int num_mov = Movimientos(Tablero, mov);

    if (evaluacion == 1){
        return turno ? (-10+profundidad) : (10-profundidad);
    }
    if (num_mov == 0){
        return 0;
    }
    
    if (turno){  // MAX
        int mejor_valor = -99999;
        for (int i=0; i<num_mov; i++){
            char casilla = Tablero[mov[i][0]][mov[i][1]];
            Tablero[mov[i][0]][mov[i][1]] = 45;

            int valor = Minimax(Tablero, 0, f, c, profundidad+1);
            
            Tablero[mov[i][0]][mov[i][1]] = casilla;

            if (valor > mejor_valor){
                mejor_valor = valor;
                if (profundidad == 0){  // ← SOLO en raíz
                    *f = mov[i][0]+1;
                    *c = mov[i][1]+1;
                }
            }
        }
        return mejor_valor;
    }
    else{  // MIN
        int mejor_valor = 99999;
        for (int i=0; i<num_mov; i++){
            char casilla = Tablero[mov[i][0]][mov[i][1]];
            Tablero[mov[i][0]][mov[i][1]] = 47;

            int valor = Minimax(Tablero, 1, f, c, profundidad+1);
            
            Tablero[mov[i][0]][mov[i][1]] = casilla;

            if (valor < mejor_valor){
                mejor_valor = valor;
                // MIN no actualiza f,c nunca (no es necesario)
            }
        }
        return mejor_valor;
    }
}