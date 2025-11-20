#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct{
	int id;
	char name[100];
	int importPrice;
	float sellPrice;
	int quantity;
}productData;

void importProductData(productData *product,int *currentProducts,int *revenue){
	//Nhap du lieu cua san pham
	int i,amout;
	char name[100];
	int importPrice,sellPrice,quantity;
	//Ten san pham
	fflush(stdin);
	printf("\nNhap ten san pham: ");
	fgets(name,sizeof(name),stdin);
	name[strcspn(name,"\n")] = '\0';
	//Tien nhap kho
	printf("Nhap gia nhap kho: ");
	scanf("%d",&importPrice);
	//Tien ban ra
	printf("Nhap tien ban ra: ");
	scanf("%d",&sellPrice);
	//So luong nhap hang
	printf("So luong muon nhap: ");
	scanf("%d",&quantity);
	//Check xem so tien hien tai co nhap duoc hang khong
	
	if(*revenue < (quantity * importPrice)){
		printf("\nDoanh thu khong du de chi tra");
	}else{
		++(*currentProducts);//Cong 1 slot
		*revenue -= (quantity * importPrice); //tru tien
		strcpy(product[*currentProducts - 1].name,name);//ap dung vao cac chi so cua san pham
		product[*currentProducts - 1].importPrice = importPrice;
		product[*currentProducts - 1].sellPrice = sellPrice;
		product[*currentProducts - 1].quantity = quantity;
		printf("\n\nDa nhap thanh cong!");
	}
	
}

void showProductList(productData *product,int *currentProducts){
	int i;
	for(i = 0;i < *currentProducts;i++){
		printf("\n\nTen sp: %s",product[i].name);
		printf("\nGia nhap vao: %d",product[i].importPrice);
		printf("\nGia ban ra: %d",product[i].sellPrice);
		printf("\nSo luong: %d",product[i].quantity);
	}
}

void importProduct(productData *product, int *currentProducts, int *revenue){
    int i, importID, quantity;
    if(*currentProducts == 0){
        printf("\nChua co san pham nao trong kho!");
        return;
    }
    
    // Hien thi danh sach san pham
    printf("\nDanh sach san pham:\n");
    for(i = 0; i < *currentProducts; i++){
        printf("ID: %d | Ten: %s | So luong: %d | Gia nhap: %d\n", 
               product[i].id, product[i].name, product[i].quantity, product[i].importPrice);
    }
    
    // Nhap ID san pham muon nhap them
    printf("\nNhap ID san pham muon nhap them: ");
    scanf("%d", &importID);
    
    // Tim san pham co ID vua nhap
    int found = 0;
    for(i = 0; i < *currentProducts; i++){
        if(product[i].id == importID){
            found = 1;
            printf("Nhap so luong muon nhap: ");
            scanf("%d", &quantity);
            
            // Kiem tra doanh thu co du de nhap hang
            if(*revenue < (quantity * product[i].importPrice)){
                printf("\nDoanh thu khong du de chi tra cho nhap hang!\n");
            } else {
                product[i].quantity += quantity;           // Cong vao so luong san pham
                *revenue -= (quantity * product[i].importPrice); // Tru tien
                printf("\nDa nhap thanh cong %d san pham %s!\n", quantity, product[i].name);
            }
            break;
        }
    }
    
    if(!found){
        printf("\nKhong tim thay san pham voi ID %d\n", importID);
    }
}

void updateProductData(productData *product, int *currentProducts){
    int i, updateID;
    if(*currentProducts == 0){
        printf("\nChua co san pham nao trong kho!");
        return;
    }
    
    // Hien thi danh sach san pham
    printf("\nDanh sach san pham:\n");
    for(i = 0; i < *currentProducts; i++){
        printf("ID: %d | Ten: %s | So luong: %d | Gia nhap: %d | Gia ban: %.2f\n", 
               product[i].id, product[i].name, product[i].quantity, product[i].importPrice, product[i].sellPrice);
    }
    
    // Nhap ID san pham muon cap nhat
    printf("\nNhap ID san pham sua doi: ");
    scanf("%d", &updateID);
    
    int found = 0;
    for(i = 0; i < *currentProducts; i++){
        if(product[i].id == updateID){
            found = 1;
            fflush(stdin);
            // Cap nhat ten
            printf("Nhap ten moi: ");
            char newName[100];
            fgets(newName, sizeof(newName), stdin);
            newName[strcspn(newName, "\n")] = '\0';
            strcpy(product[i].name, newName);
            
            // Cap nhat gia nhap
            printf("Nhap gia nhap moi: ");
            scanf("%d", &product[i].importPrice);
            
            // Cap nhat gia ban
            printf("Nhap gia ban moi: ");
            scanf("%f", &product[i].sellPrice);
            
            // Cap nhat so luong
            printf("Nhap so luong moi: ");
            scanf("%d", &product[i].quantity);
            
            printf("\nDa cap nhat thanh cong san pham ID %d!\n", updateID);
            break;
        }
    }
    
    if(!found){
        printf("\nKhong tim thay san pham voi ID %d\n", updateID);
    }
}


void sortProductsByPrice(productData *product, int *currentProducts){
    int i, j, mode;
    productData temp;

    printf("Chon kieu sap xep 0(Giam dan) | 1(Tang dan): ");
    scanf("%d", &mode);

    for(i = 1; i < *currentProducts; i++){
        temp = product[i];
        j = i - 1;

        if(mode == 1){
            // Tang dan
            while(j >= 0 && product[j].sellPrice > temp.sellPrice){
                product[j+1] = product[j];
                j--;
            }
        } else {
            // Giam dan
            while(j >= 0 && product[j].sellPrice < temp.sellPrice){
                product[j+1] = product[j];
                j--;
            }
        }

        product[j+1] = temp;
    }

    printf("\nSap xep thanh cong!\n");
}


void searchProduct(productData *product, int *currentProducts){
    if(*currentProducts == 0){
        printf("\nKho trong, khong co san pham!");
        return;
    }
    
    char keyword[100];
    fflush(stdin);
    printf("\nNhap ten san pham can tim: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    printf("\nKet qua tim kiem:\n");
    int found = 0;

    for(int i = 0; i < *currentProducts; i++){
        if(strstr(product[i].name, keyword) != NULL){
            printf("\nID: %d\nTen: %s\nGia ban: %.2f\nSo luong: %d\n",
                   product[i].id, product[i].name, product[i].sellPrice, product[i].quantity);
            found = 1;
        }
    }

    if(!found){
        printf("\nKhong tim thay san pham!\n");
    }
}

void sellProduct(productData *product, int *currentProducts, int *revenue){
    if(*currentProducts == 0){
        printf("\nChua co san pham nao trong kho!");
        return;
    }
    
    int id, quantity;
    printf("\nNhap ID san pham muon ban: ");
    scanf("%d", &id);

    int found = 0;
    for(int i = 0; i < *currentProducts; i++){
        if(product[i].id == id){
            found = 1;

            printf("Nhap so luong muon ban: ");
            scanf("%d", &quantity);

            if(quantity > product[i].quantity){
                printf("\nKhong du so luong de ban!\n");
            } else {
                product[i].quantity -= quantity;
                *revenue += (int)(product[i].sellPrice * quantity);
                printf("\nBan thanh cong %d san pham %s!\n", quantity, product[i].name);
            }
            break;
        }
    }

    if(!found){
        printf("\nKhong tim thay san pham!\n");
    }
}

void showRevenue(int *revenue){
    printf("\nDoanh thu hien tai: %d\n", *revenue);
}


int main(){
	int revenue = 99999999999;
	productData products[100];
	int currentProducts = 0;
	int i,select;
	
	do{
		printf("\n\n\n=============MENU=============");
		printf("\n1.Nhap thong tin san pham");
		printf("\n2.Hien thi danh sach san pham");
		printf("\n3.Nhap san pham");
		printf("\n4.Cap nhat thong tin san pham");
		printf("\n5.Sap xep san pham theo gia");
		printf("\n6.Tim kiem san pham");
		printf("\n7.Ban san pham");
		printf("\n8.Doanh thu hien tai");
		printf("\n9.Thoat");
		
		printf("\n\n\nNhap lua chon cua ban: ");
		scanf("%d",&select);
		
		switch(select){
			case 1:
				importProductData(products,&currentProducts,&revenue);
				break;
			case 2:
				showProductList(products,&currentProducts);
				break;
			case 3:
				importProduct(products,&currentProducts,&revenue);
				break;
			case 4:
				updateProductData(products,&currentProducts);
				break;
			case 5:
				sortProductsByPrice(products,&currentProducts);
				break;
			case 6:
			    searchProduct(products, &currentProducts);
			    break;
			case 7:
			    sellProduct(products, &currentProducts, &revenue);
			    break;
			case 8:
			    showRevenue(&revenue);
			    break;
		}
		
	}while(1);
	
	
	return 0;
}
