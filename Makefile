abrirDataset:
	gcc -g abrirDataset.c -c

guardarEnArray:
	gcc -g guardarEnArray.c -c

normalizar:
	gcc -g normalizar.c -c

esExito:
	gcc -g esExito.c -c

knn:
	gcc -g knn.c -c

calcularK:
	gcc -g calcularK.h

main:
	gcc -g main.c abrirDataset.o guardarEnArray.o normalizar.o esExito.o knn.o calcularK.o -o main

al: abrirDataset guardarEnArray normalizar esExito knn calcularK main