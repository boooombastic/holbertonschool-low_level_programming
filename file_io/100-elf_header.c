#include <elf.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * exit_error - prints an error message to stderr and exits with code 98
 * @msg: error message format string
 * @arg: argument string for the message
 */
void exit_error(const char *msg, const char *arg)
{
	dprintf(STDERR_FILENO, msg, arg);
	exit(98);
}

/**
 * print_magic_class_data - prints Magic, Class, Data, and Version fields
 * @e_ident: pointer to the ELF identification array
 */
void print_magic_class_data(unsigned char *e_ident)
{
	int i;

	printf("ELF Header:\n  Magic:   ");
	for (i = 0; i < EI_NIDENT; i++)
		printf("%02x%s", e_ident[i], (i < EI_NIDENT - 1) ? " " : "\n");
	printf("  Class:                             ");
	if (e_ident[EI_CLASS] == ELFCLASSNONE)
		printf("none\n");
	else if (e_ident[EI_CLASS] == ELFCLASS32)
		printf("ELF32\n");
	else if (e_ident[EI_CLASS] == ELFCLASS64)
		printf("ELF64\n");
	else
		printf("<unknown: %x>\n", e_ident[EI_CLASS]);
	printf("  Data:                              ");
	if (e_ident[EI_DATA] == ELFDATANONE)
		printf("none\n");
	else if (e_ident[EI_DATA] == ELFDATA2LSB)
		printf("2's complement, little endian\n");
	else if (e_ident[EI_DATA] == ELFDATA2MSB)
		printf("2's complement, big endian\n");
	else
		printf("<unknown: %x>\n", e_ident[EI_DATA]);
	printf("  Version:                           %d%s\n",
	       e_ident[EI_VERSION],
	       (e_ident[EI_VERSION] == EV_CURRENT) ? " (current)" : "");
}

/**
 * print_osabi - prints OS/ABI and ABI Version fields
 * @e_ident: pointer to the ELF identification array
 */
void print_osabi(unsigned char *e_ident)
{
	unsigned char os = e_ident[EI_OSABI];

	printf("  OS/ABI:                            ");
	if (os == ELFOSABI_SYSV)
		printf("UNIX - System V\n");
	else if (os == ELFOSABI_HPUX)
		printf("UNIX - HP-UX\n");
	else if (os == ELFOSABI_NETBSD)
		printf("UNIX - NetBSD\n");
	else if (os == ELFOSABI_LINUX)
		printf("UNIX - GNU\n");
	else if (os == ELFOSABI_SOLARIS)
		printf("UNIX - Solaris\n");
	else if (os == ELFOSABI_AIX)
		printf("UNIX - AIX\n");
	else if (os == ELFOSABI_IRIX)
		printf("UNIX - IRIX\n");
	else if (os == ELFOSABI_FREEBSD)
		printf("UNIX - FreeBSD\n");
	else if (os == ELFOSABI_TRU64)
		printf("UNIX - TRU64\n");
	else if (os == ELFOSABI_MODESTO)
		printf("Novell - Modesto\n");
	else if (os == ELFOSABI_OPENBSD)
		printf("UNIX - OpenBSD\n");
	else if (os == ELFOSABI_ARM)
		printf("ARM\n");
	else if (os == ELFOSABI_STANDALONE)
		printf("Standalone App\n");
	else
		printf("<unknown: %x>\n", os);
	printf("  ABI Version:                       %d\n",
	       e_ident[EI_ABIVERSION]);
}

/**
 * print_type_entry - prints Type and Entry point address fields
 * @hdr: raw ELF header bytes
 */
void print_type_entry(unsigned char *hdr)
{
	uint16_t type;
	uint64_t entry = 0;
	int i, bytes, be = (hdr[EI_DATA] == ELFDATA2MSB);

	type = be ? ((uint16_t)hdr[16] << 8) | hdr[17]
		  : ((uint16_t)hdr[17] << 8) | hdr[16];

	printf("  Type:                              ");
	if (type == ET_NONE)
		printf("NONE (None)\n");
	else if (type == ET_REL)
		printf("REL (Relocatable file)\n");
	else if (type == ET_EXEC)
		printf("EXEC (Executable file)\n");
	else if (type == ET_DYN)
		printf("DYN (Shared object file)\n");
	else if (type == ET_CORE)
		printf("CORE (Core file)\n");
	else
		printf("<unknown: %x>\n", type);

	bytes = (hdr[EI_CLASS] == ELFCLASS64) ? 8 : 4;
	for (i = 0; i < bytes; i++)
	{
		if (be)
			entry = (entry << 8) | hdr[24 + i];
		else
			entry |= ((uint64_t)hdr[24 + i] << (8 * i));
	}
	printf("  Entry point address:               0x%lx\n",
	       (unsigned long)entry);
}

/**
 * main - displays information contained in the ELF header of an ELF file
 * @argc: argument count
 * @argv: argument vector
 *
 * Return: 0 on success, 98 on error
 */
int main(int argc, char **argv)
{
	int fd;
	ssize_t n;
	unsigned char hdr[64];

	if (argc != 2)
		exit_error("Usage: elf_header elf_filename\n", "");

	fd = open(argv[1], O_RDONLY);
	if (fd == -1)
		exit_error("Error: Can't read from file %s\n", argv[1]);

	n = read(fd, hdr, sizeof(hdr));
	if (n < 16 || hdr[0] != ELFMAG0 || hdr[1] != ELFMAG1 ||
	    hdr[2] != ELFMAG2 || hdr[3] != ELFMAG3)
	{
		close(fd);
		exit_error("Error: %s is not an ELF file\n", argv[1]);
	}
	if ((hdr[EI_CLASS] == ELFCLASS32 && n < 52) ||
	    (hdr[EI_CLASS] == ELFCLASS64 && n < 64))
	{
		close(fd);
		exit_error("Error: %s is not a valid ELF file\n", argv[1]);
	}

	print_magic_class_data(hdr);
	print_osabi(hdr);
	print_type_entry(hdr);

	if (close(fd) == -1)
		exit_error("Error: Can't close fd %s\n", argv[1]);
	return (0);
}
