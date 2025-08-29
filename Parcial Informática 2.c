#include <stdio.h>
#include <string.h>
#include <stdbool.h>

struct libros{
	char titulo[100];
	char autor[50];
	int publicacion;
	
};
void menu(){
    printf("1)Cargar libros.\n");
	printf("2)Mostrar libros.\n");
	printf("3)Buscar libros.\n");
	printf("4)Guardar lista.\n");
	printf("5)Buscar en lista desde archivo.\n");
	printf("6)Salir.\n");
}
void cargar_libros(struct libros c[20],int cantidad){
	printf("Ingrese el título del libro: \n");
	scanf("%s",c[cantidad].titulo);
	printf("Ingrese el nombre del autor: \n");
	scanf("%s",c[cantidad].autor);
	printf("Ingrese el año de publicación: \n");
	scanf("%i",&c[cantidad].publicacion);
	printf("Libro cargado correctamente.\n");
}
void mostrar_libros(struct libros c[20],int cantidad){
    int i;
    for(i=0;i<cantidad;i++){
		printf("Título:%s\n",c[i].titulo);
		printf("Autor:%s\n",c[i].autor);
		printf("Año de publicación:%i\n\n",c[i].publicacion);
    }
}
void buscar_libros(struct libros c[20],int cantidad){
    int opcion,resultado,buscar,i;
	char busqueda[100];
	bool encontrado=false;
	printf("1)Título.\n");
	printf("2)Autor.\n");
	printf("3)Año de publicación.\n");
	printf("Seleccione la opción que desee:\n");
	scanf("%i",&opcion);
	switch(opcion){
	case 1: 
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
	case 2: 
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
	case 3: 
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
void guardar_lista(struct libros c[20],int cantidad){
	FILE *lista=fopen("Lista.dat","wb");
	
	if(lista==NULL){
		printf("Problemas al guardar lista");
		return;
	}
	fwrite(&cantidad,sizeof(int),1,lista);
	fwrite(c,sizeof(struct libros),cantidad,lista);
	fclose(lista);
	printf("Lista guardada correctamente.\n");
}
bool buscar_en_archivo(struct libros c[20],int *cantidad){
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
	bool inicio=false;
	struct libros coleccion[20];
	printf("\tBienvenido a gestor de libros\n\n");
	do{
		menu();
		printf("Seleccione la opción que desee: \n");
		scanf("%i",&opcion);
		switch(opcion){
		case 1: 
			inicio=true;
			cargar_libros(coleccion,cantidad);
			cantidad++;
			break;
		case 2: if(inicio){
			mostrar_libros(coleccion,cantidad);
			break;
		}
		else{
			printf("Primero tienes que cargar libros (opción 1).\n");
			break;
		}
		case 3: if(inicio){
			buscar_libros(coleccion,cantidad);
			break;
		}
		else{
			printf("Primero tienes que cargar libros (opción 1).\n");
			break;
		}
		case 4: if(inicio){
			guardar_lista(coleccion,cantidad);
			break;
		}
		else{
			printf("Primero tienes que cargar libros (opción 1).\n");
			break;
		}
		case 5: if(buscar_en_archivo(coleccion,&cantidad)){
		    inicio=true;
			buscar_libros(coleccion,cantidad);
			break;
		}
		else{
			break;
		}
		case 6:
			printf("Gracias por utilizar Gestor de libros!!.\n");
			break;
		}
	} while(opcion!=6);
	
	return 0;
}

