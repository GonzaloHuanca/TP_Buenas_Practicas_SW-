#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIBROS 20
#define MAX_TITULO 100
#define MAX_AUTOR 50
// Definición de la estructura que representa un libro
struct libros{
	char titulo[MAX_TITULO];
	char autor[MAX_AUTOR];
	int publicacion;
	
};
// Muestra el menú principal del programa
void menu(){
    printf("1)Cargar libros.\n");
	printf("2)Mostrar libros.\n");
	printf("3)Buscar libros.\n");
	printf("4)Guardar lista.\n");
	printf("5)Buscar en lista desde archivo.\n");
	printf("6)Salir.\n");
}
// Permite ingresar un nuevo libro en la colección
void cargar_libros(struct libros c[MAX_LIBROS],int cantidad){
	printf("Ingrese el título del libro: \n");
	scanf("%s",c[cantidad].titulo);
	printf("Ingrese el nombre del autor: \n");
	scanf("%s",c[cantidad].autor);
	printf("Ingrese el año de publicación: \n");
	scanf("%i",&c[cantidad].publicacion);
	printf("Libro cargado correctamente.\n");
}
// Muestra en pantalla todos los libros almacenados	
void mostrar_libros(struct libros c[MAX_LIBROS],int cantidad){
    int i;
    for(i=0;i<cantidad;i++){
		printf("Título:%s\n",c[i].titulo);
		printf("Autor:%s\n",c[i].autor);
		printf("Año de publicación:%i\n\n",c[i].publicacion);
    }
}
// Permite buscar libros por título, autor o año de publicación	
void buscar_libros(struct libros c[MAX_LIBROS],int cantidad){
    int opcion,resultado,buscar,i;
	char busqueda[MAX_LIBROS];
	bool encontrado=false;
	printf("1)Título.\n");
	printf("2)Autor.\n");
	printf("3)Año de publicación.\n");
	printf("Seleccione la opción que desee:\n");
	scanf("%i",&opcion);
	switch(opcion){
	case 1:// Búsqueda por título
		printf("Ingrese el título del libro: \n");
	    scanf("%s",busqueda);
		for(i=0;i<cantidad;i++){
			resultado=strcmp(busqueda,c[i].titulo);
			if(resultado==0){
				encontrado=true;
				printf("Los siguientes libros coinciden con su busqueda: \n\n");
				printf("Título:%s\n",c[i].titulo);
				printf("Autor:%s\n",c[i].autor);
				printf("Año de publicación:%i\n\n",c[i].publicacion);
			}
		}
		if(!encontrado){
			printf("No se encontró el libro.\n");
		}
		break;
	case 2:// Búsqueda por autor
		printf("Ingrese el autor del libro: \n");
		scanf("%s",busqueda);
		for(i=0;i<cantidad;i++){
			resultado=strcmp(busqueda,c[i].autor);
			if(resultado==0){
				encontrado=true;
				printf("Los siguientes libros coinciden con su busqueda: \n\n");
				printf("Título:%s\n",c[i].titulo);
				printf("Autor:%s\n",c[i].autor);
				printf("Año de publicación:%i\n\n",c[i].publicacion);
			}
		}
		if(!encontrado){
			printf("No se encontró el libro.\n");
		}
		break;
	case 3:// Búsqueda por año de publicación 
		printf("Ingrese el año de publicación: \n");
		scanf("%i",&buscar);
		for(i=0;i<cantidad;i++){
			if(buscar==c[i].publicacion){
				encontrado=true;
				printf("Los siguientes libros coinciden con su busqueda: \n\n");
				printf("Título:%s\n",c[i].titulo);
				printf("Autor:%s\n",c[i].autor);
				printf("Año de publicación:%i\n\n",c[i].publicacion);
			}
		}
		if(!encontrado){
			printf("No se encontró el libro.\n");
		}
		break;
	default:{
		printf("Opción incorrecta.\n");
		break;
	}
	}
}
// Guarda la lista de libros en un archivo binario	
void guardar_lista(struct libros c[MAX_LIBROS],int cantidad){
	FILE *lista=fopen("Lista.dat","wb");// Abrir archivo en modo binario escritura
	
	if(lista==NULL){
		printf("Problemas al guardar lista");
		return;
	}
	fwrite(&cantidad,sizeof(int),1,lista);
	fwrite(c,sizeof(struct libros),cantidad,lista);
	fclose(lista);
	printf("Lista guardada correctamente.\n");
}
// Carga libros desde un archivo binario	
bool buscar_en_archivo(struct libros c[MAX_LIBROS],int *cantidad){
	FILE *lista=fopen("lista.dat","rb");
	
	if(lista==NULL){
		printf("Problemas al abir archivo.\n");
		return false;
	}
	
	fread(cantidad,sizeof(int),1,lista);
	fread(c,sizeof(struct libros),*cantidad,lista);
	fclose(lista);
	return true;
}
int main(int argc, char *argv[]) {
    int opcion,cantidad=0;
	bool inicio=false;//>Indica si ya se ingresaron libros
	struct libros coleccion[MAX_LIBROS];
	printf("\tBienvenido a gestor de libros\n\n");
	do{
		menu();
		printf("Seleccione la opción que desee: \n");
		scanf("%i",&opcion);
		switch(opcion){
		case 1: // Cargar libro
			inicio=true;
			cargar_libros(coleccion,cantidad);
			cantidad++;
			break;
		case 2: if(inicio){ //Mostrar todos los libros
			mostrar_libros(coleccion,cantidad);
			break;
		}
		else{
			printf("Primero tienes que cargar libros (opción 1).\n");
			break;
		}
		case 3: if(inicio){//Buscar libros
			buscar_libros(coleccion,cantidad);
			break;
		}
		else{
			printf("Primero tienes que cargar libros (opción 1).\n");
			break;
		}
		case 4: if(inicio){//Guardar en archivo
			guardar_lista(coleccion,cantidad);
			break;
		}
		else{
			printf("Primero tienes que cargar libros (opción 1).\n");
			break;
		}
		case 5: if(buscar_en_archivo(coleccion,&cantidad)){ //Cargar libros desde el archivo y buscar
		    inicio=true;
			buscar_libros(coleccion,cantidad);
			break;
		}
		else{
			break;
		}
		case 6:// Salir
			printf("Gracias por utilizar Gestor de libros!!.\n");
			break;
		}
	} while(opcion!=6);//
	
	return 0;
}

