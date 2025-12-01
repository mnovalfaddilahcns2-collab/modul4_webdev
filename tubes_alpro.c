#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define FILENAME "gula_darah.txt"

typedef struct {
    int kadar;
    char waktu[20];
    char status[20];
} GulaDarahRecord;

GulaDarahRecord records[MAX_RECORDS];
int record_count = 0;

const char* get_status(int kadar) {
    if (kadar < 70) return "Rendah";
    else if (kadar <= 130) return "Normal";
    else return "Tinggi";
}

void get_current_time(char* buffer) {
    time_t rawtime;
    struct tm* timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", timeinfo);
}

void add_record(int kadar) {
    if (record_count >= MAX_RECORDS) {
        printf("Penyimpanan penuh. Menghapus data lama.\n");
        record_count = 0;
    }

    get_current_time(records[record_count].waktu);
    records[record_count].kadar = kadar;
    strcpy(records[record_count].status, get_status(kadar));

    record_count++;
}

void save_to_file() {
    FILE* file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Gagal membuka file.\n");
        return;
    }

    for (int i = 0; i < record_count; i++) {
        fprintf(file, "%d,%s,%s\n", records[i].kadar, records[i].waktu, records[i].status);
    }

    fclose(file);
    printf("Data berhasil disimpan ke file.\n");
}

void load_from_file() {
    FILE* file = fopen(FILENAME, "r");
    if (file == NULL) return;

    record_count = 0;
    while (fscanf(file, "%d,%[^,],%s\n", &records[record_count].kadar,
           records[record_count].waktu, records[record_count].status) == 3) {
        record_count++;
        if (record_count >= MAX_RECORDS) break;
    }

    fclose(file);
}

void display_history() {
    printf("\nRiwayat Kadar Gula Darah:\n");
    printf("-----------------------------------------------------------\n");
    printf("No. | Kadar | Waktu              | Status\n");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < record_count; i++) {
        // Set warna sesuai status
        if (strcmp(records[i].status, "Normal") == 0) {
            printf("\033[0;32m");  // Hijau
        } else if (strcmp(records[i].status, "Tinggi") == 0) {
            printf("\033[0;31m");  // Merah
        } else {
            printf("\033[0;33m");  // Kuning
        }

        // Cetak data
        printf("%-3d | %-5d | %-18s | %-7s", 
               i + 1, records[i].kadar, records[i].waktu, records[i].status);

        // Reset warna
        printf("\033[0m\n");
    }
    printf("-----------------------------------------------------------\n");
}

void sort_by_kadar() {
    for (int i = 0; i < record_count - 1; i++) {
        for (int j = i + 1; j < record_count; j++) {
            if (records[i].kadar > records[j].kadar) {
                GulaDarahRecord temp = records[i];
                records[i] = records[j];
                records[j] = temp;
            }
        }
    }
    printf("Data berhasil diurutkan berdasarkan kadar.\n");
}

void search_by_kadar(int target) {
    int found = 0;
    printf("\nHasil pencarian untuk kadar %d mg/dL:\n", target);
    printf("-----------------------------------------------------------\n");
    printf("No. | Kadar | Waktu              | Status\n");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < record_count; i++) {
        if (records[i].kadar == target) {
            // Tambahkan warna juga di sini jika diinginkan
            if (strcmp(records[i].status, "Normal") == 0)
                printf("\033[0;32m");
            else if (strcmp(records[i].status, "Tinggi") == 0)
                printf("\033[0;31m");
            else
                printf("\033[0;33m");

            printf("%-3d | %-5d | %-18s | %-7s\033[0m\n",
                   i + 1, records[i].kadar, records[i].waktu, records[i].status);

            found = 1;
        }
    }

    if (!found) {
        printf("Tidak ditemukan data.\n");
    }
    printf("-----------------------------------------------------------\n");
}

int main() {
    load_from_file();
    int choice;

    do {
        system("cls");  // Windows, gunakan "clear" jika di Linux/macOS
        printf("||======================================||\n");
        printf("||     Aplikasi Pemantau Gula Darah     ||\n");
        printf("||======================================||\n");
        printf("|| 1. Tambah Data Kadar Gula Darah      ||\n");
        printf("|| 2. Urutkan Data Berdasarkan Kadar    ||\n");
        printf("|| 3. Cari Data Berdasarkan Kadar       ||\n");
        printf("|| 4. Tampilkan Riwayat                 ||\n");
        printf("|| 5. Simpan Data ke File               ||\n");
        printf("|| 6. Keluar                            ||\n");
        printf("||======================================||\n");
        printf("Pilihan Anda: ");
        scanf("%d", &choice);

        system("cls");

        switch (choice) {
            case 1: {
                int kadar;
                printf("Masukkan kadar gula darah (mg/dL): ");
                scanf("%d", &kadar);
                add_record(kadar);
                printf("Data berhasil ditambahkan.\n");
                break;
            }
            case 2:
                sort_by_kadar();
                break;
            case 3: {
                int target;
                printf("Masukkan kadar yang dicari: ");
                scanf("%d", &target);
                search_by_kadar(target);
                break;
            }
            case 4:
                display_history();
                break;
            case 5:
                save_to_file();
                break;
            case 6:
                printf("Terima kasih telah menggunakan aplikasi.\n");
                break;
            default:
                printf("Pilihan tidak valid.\n");
        }

        if (choice != 6) {
            printf("\nTekan Enter untuk kembali ke menu...");
            getchar(); getchar();
        }

    } while (choice != 6);

    return 0;
}