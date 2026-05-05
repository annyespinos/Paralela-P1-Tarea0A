#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

int main(){
    int altura=512; //filas
    int anchura=512; //columnas
    FILE* imagen=fopen("lena512x512.raw", "rb");//abrir y leer el fichero binario de la practica

    //Reserva memoria para la matriz con 2 filas y 2 columnas mas para poner la imagen en el centro
    unsigned char** matriz_imagen = (unsigned char**)malloc((altura+2) * sizeof(unsigned char*)); 
    //a las filas (altura) le sumo 2 filas mas 
    for(int i = 0; i < altura+2; i++){ //for para reservar cada fila (altura)
        matriz_imagen[i] = (unsigned char*)malloc((anchura+2) * sizeof(unsigned char));  
    //a las columnas (anchura) tambien les sumo 2 columnas mas
        if(i!=0 && i!=altura+1){ //para saber que estoy en la ultima fila(altura)
            for(int j=1; j<anchura+1; j++){ //para meter la imagen dentro de la matriz grande
                //tengo que pasar de la primera columna y de la ultima columna por eso
                //anchura+1 pasa de la primera columna y j(filas) empieza en 1 para pasar de la primera fila
                fread(&matriz_imagen[i][j], sizeof(unsigned char), 1, imagen); 
                //para leer y escribir en toda la matriz con una sola instruccion
                //voy al archivo imagen
                //cojo un solo dato
                //el dato ocupa lo q ocupa un sizeof(unsigned char)
                //y lo meto en la matriz
                //para coger pixel a pixel y meterlo en sus correspondientes sitios de la matriz
                //i filas(altura)
                //j columnas(anchura)
            }
        }
    }
    
    for(int i=1; i<anchura+1; i++){
        //i=1 para empezar en la columna 1 y anchura+1 para llegar a la columna 11
        matriz_imagen[0][i]=matriz_imagen[2][i];
        //quiero poner en la fila 0 lo que hay en la fila 2
        //i es columnas(anchura)
    }
    for(int i=1; i<anchura+1; i++){
        //i=1 para empezar en la columna 1 y anchura+1 para llegar a la columna 11
        matriz_imagen[altura+1][i]=matriz_imagen[altura-1][i];
        //quiero poner en la fila 11 lo que hay en la fila 9
        //i es columnas(anchura)
    }

    for(int i=1; i<altura+1; i++){
        //i=1 para empezar en la fila 1 y altura+1 para llegar a la fila 11
        matriz_imagen[i][0]=matriz_imagen[i][2];
        //quiero poner en la columna 0 lo que hay en la columna 2
        //i es fila(altura)

    }
    for(int i=1; i<altura+1; i++){
        //i=1 para empezar en la fila 1 y altura+1 para llegar a la fila 11
        matriz_imagen[i][anchura+1]=matriz_imagen[i][anchura-1];
        //quiero poner en la columna 11 lo que hay en la columna 9
        //i es fila(altura)
    }
    /*vector[i]=vector[i+500] para copiar la cosa de un vectoren otro vector
    en la posicion 0 va a poner lo que hay en la posicion 500
    en la posicion 1 va a poner lo que haya en la poscion 500+1*/

    //esquinas
    matriz_imagen[0][0]=matriz_imagen[2][2]; //esquina superior izquierda
    //pongo en la esquina 0 columna 0 lo que en la fila 2 columna 2
    matriz_imagen[0][anchura+1]=matriz_imagen[2][anchura-1];
    //pongo en la esquina 0 columna 1 lo que en la fila 2 columna -1
    matriz_imagen[altura+1][0]=matriz_imagen[altura-1][2];
    //pongo en la esquina 1 columna 0 lo que en la fila -1 columna 2
    matriz_imagen[altura+1][anchura+1]=matriz_imagen[altura-1][anchura-1];
    //pongo en la esquina 1 columna 1 lo que en la fila -1 columna -1


    //MEDIA
    //reservo una matriz para la media
    unsigned char** matriz_media = (unsigned char**)malloc(altura * sizeof(unsigned char*));
    //* altura(filas) porque el tamaño es el mismo que las variables de arriba (512)
    for(int i = 0; i < altura; i++){ //for para reservar cada fila(altura)
        matriz_media[i] = (unsigned char*)malloc(anchura * sizeof(unsigned char));
    //* anchura(columnas) porque el tamaño es el mismo que las variables de arriba (512)
    }

    
    for(int i=1; i<altura+1; i++){ 
        for(int j=1; j<anchura+1; j++){
            //sumo todos los numeros
            matriz_media[i-1][j-1]= (matriz_imagen[i][j] + matriz_imagen[i-1][j-1]/*3 esquina superior izquierda*/ 
            + matriz_imagen[i-1][j]/*5*/ + matriz_imagen[i-1][j+1]/*3 esquina superior derecha*/ 
            + matriz_imagen[i][j-1]/*6 izquierda*/ + matriz_imagen[i][j+1]/*6 derecha*/ 
            + matriz_imagen[i+1][j+1]/*3 esquina derecha inferior*/
            + matriz_imagen[i+1][j]/*5 abajo*/ + matriz_imagen[i+1][j-1]/*3 esquina inferior izquierda*/ ) /9;
        }
    }
    printf("estoy aqui");
    //SOLBEL
    //reservo una matriz para el sobel
     unsigned char** matriz_sobel = (unsigned char**)malloc(altura * sizeof(unsigned char*));
     //* altura(filas) porque el tamaño es el mismo que las variables de arriba (512)
    for(int i = 0; i < altura; i++){ //for para reservar cada fila
        matriz_sobel[i] = (unsigned char*)malloc(anchura * sizeof(unsigned char));
    //* anchura(columnas) porque el tamaño es el mismo que las variables de arriba (512)
    }

     for(int i=2; i<altura; i++){ //filas
        for(int j=2; j<anchura; j++){
            //sumo todos los numeros y los multilico por los datos de C
            int C= ( (matriz_imagen[i][j] *0) + (matriz_imagen[i-1][j-1] *-1)/*3 esquina superior izquierda*/ 
            + (matriz_imagen[i-1][j] *0) /*5*/ + (matriz_imagen[i-1][j+1] *1)/*3 esquina superior derecha*/ 
            + (matriz_imagen[i][j-1] *-2)/*6 izquierda*/ + (matriz_imagen[i][j+1] *2)/*6 derecha*/ 
            + (matriz_imagen[i+1][j+1] *1)/*3 esquina derecha inferior*/
            + (matriz_imagen[i+1][j] *0)/*5 abajo*/ + (matriz_imagen[i+1][j-1] *-1)/*3 esquina inferior izquierda*/ );


            int F= ( (matriz_imagen[i][j] *0) + (matriz_imagen[i-1][j-1] *-1)/*3 esquina superior izquierda*/ 
            //sumo todos los numeros y los multilico por los datos de C 
            + (matriz_imagen[i-1][j] *-2) /*5*/ + (matriz_imagen[i-1][j+1] *-1)/*3 esquina superior derecha*/ 
            + (matriz_imagen[i][j-1] *0)/*6 izquierda*/ + (matriz_imagen[i][j+1] *0)/*6 derecha*/ 
            + (matriz_imagen[i+1][j+1] *1)/*3 esquina derecha inferior*/
            + (matriz_imagen[i+1][j] *2)/*5 abajo*/ + (matriz_imagen[i+1][j-1] *1)/*3 esquina inferior izquierda*/ );

            matriz_sobel[i-1][j-1]= sqrt(pow(C,2) + pow(F,2)); //la formula de las narices que es con pow
        }
    }
    for(int i=1; i<anchura; i++){
        //i=1 para empezar en la columna 1 y anchura+1 para llegar a la columna 11
        matriz_sobel[0][i]=matriz_sobel[2][i];
        //quiero poner en la fila 0 lo que hay en la fila 2
        //i es columnas(anchura)
    }
    for(int i=1; i<anchura; i++){
        //i=1 para empezar en la columna 1 y anchura+1 para llegar a la columna 11
        matriz_sobel[altura-1][i]=matriz_sobel[altura-3][i];
        //quiero poner en la fila 9 lo que hay en la fila-3
        //i es columnas(anchura)
    }

    for(int i=1; i<altura; i++){
        //i=1 para empezar en la fila 1 y altura+1 para llegar a la fila 11
        matriz_sobel[i][0]=matriz_sobel[i][2];
        //quiero poner en la columna 0 lo que hay en la columna 2
        //i es fila(altura)

    }
    for(int i=1; i<altura; i++){
        //i=1 para empezar en la fila 1 y altura+1 para llegar a la fila 11
        matriz_sobel[i][anchura-1]=matriz_sobel[i][anchura-3];
        //quiero poner en la columna 9 lo que hay en la columna-3
        //i es fila(altura)
    }
    /*vector[i]=vector[i+500] para copiar la cosa de un vectoren otro vector
    en la posicion 0 va a poner lo que hay en la posicion 500
    en la posicion 1 va a poner lo que haya en la poscion 500+1*/

    //esquinas
    matriz_sobel[0][0]=matriz_sobel[2][2]; //esquina superior izquierda
    //pongo en la esquina 0 columna 0 lo que en la fila 2 columna 2
    matriz_sobel[0][anchura-1]=matriz_sobel[2][anchura-3];
    //pongo en la esquina 0 columna 1 lo que en la fila 2 columna -1
    matriz_sobel[altura-1][0]=matriz_sobel[altura-3][2];
    //pongo en la esquina 1 columna 0 lo que en la fila -1 columna 2
    matriz_sobel[altura-1][anchura-1]=matriz_sobel[altura-3][anchura-3];
    //pongo en la esquina 1 columna 1 lo que en la fila -1 columna -1
    fclose(imagen);//cierro el fichero porque ya he terminado de usarlo

    for(int i=0; i<altura+2; i++){ //for para las filas
     //en la matriz imagen la altura(filas) tienen 2 mas
		free(matriz_imagen[i]);
	}
    for(int i=0; i<altura; i++){ //for para las filas
		free(matriz_media[i]);
	}
    for(int i=0; i<altura; i++){ //for para las filas
		free(matriz_sobel[i]);
	}
    //libero memoria para las 3 matrices
    free(matriz_imagen);
    free(matriz_media);
    free(matriz_sobel);

return 0;
    }