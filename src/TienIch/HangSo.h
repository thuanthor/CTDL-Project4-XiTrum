#ifndef HANGSO_H_INCLUDED_
#define HANGSO_H_INCLUDED_

#include <cstddef>

// Cac hang so kich thuoc va rang buoc du lieu
const int DO_DAI_MA_HANG = 4;
const int DO_DAI_SO_DIEN_THOAI = 10;
const int DO_DAI_TEN_TOI_THIEU = 2;
const int SO_CHU_SO_TOI_DA = 15;
const int DO_DAI_NAM = 4;
const int DO_DAI_NGAY_THANG_TOI_DA = 2;

const int NGAY_MAC_DINH = 1;
const int THANG_MAC_DINH = 1;
const int NAM_MAC_DINH = 2000;
const int NAM_TOI_THIEU = 1900;
const int NAM_TOI_DA = 9999;
const int THANG_TOI_THIEU = 1;
const int THANG_TOI_DA = 12;
const int SO_THANG_TRONG_NAM = 12;
const int NGAY_TOI_THIEU = 1;
const int NGAY_THANG_HAI_THUONG = 28;
const int NGAY_THANG_HAI_NHUAN = 29;
const int NGAY_THANG_THUONG_30 = 30;
const int NGAY_THANG_THUONG_31 = 31;
const int THANG_HAI = 2;

const long long GIA_BAN_TOI_THIEU = 1000LL;
const long long GIA_BAN_TOI_DA = 1000000000LL;
const long long BOI_SO_GIA_BAN = 1000LL;
const long long SO_LUONG_TON_TOI_THIEU = 0LL;
const long long SO_LUONG_DAT_TOI_THIEU = 1LL;
const long long SO_LUONG_TOI_DA = 1000000LL;
const int SO_DON_BAT_DAU = 1;
const long long SO_THU_TU_DON_TOI_THIEU = 1LL;
const long long SO_THU_TU_DON_TOI_DA = 999999999LL;
const long long THANH_TIEN_TOI_THIEU = 0LL;
const long long THANH_TIEN_TOI_DA = 1000000000000LL;

// Cac hang so he thong, UTF-8 va giao dien
const int SO_LAN_DANG_NHAP_TOI_DA = 3;
const unsigned int MA_TRANG_UTF8 = 65001U;
const unsigned int KICH_THUOC_BO_DEM_CONSOLE = 1024U;
const unsigned char UTF8_GIOI_HAN_ASCII = 0x80;
const unsigned char UTF8_MAT_NA_TIEP_NOI = 0xC0;
const unsigned char UTF8_GIA_TRI_TIEP_NOI = 0x80;
const unsigned char UTF8_DAU_2_BYTE_MIN = 0xC2;
const unsigned char UTF8_DAU_2_BYTE_MAX = 0xDF;
const unsigned char UTF8_DAU_3_BYTE_MIN = 0xE0;
const unsigned char UTF8_DAU_3_BYTE_MAX = 0xEF;
const unsigned char UTF8_DAU_4_BYTE_MIN = 0xF0;
const unsigned char UTF8_DAU_4_BYTE_MAX = 0xF4;
const size_t UTF8_DO_DAI_2_BYTE = 2;
const size_t UTF8_DO_DAI_3_BYTE = 3;
const size_t UTF8_DO_DAI_4_BYTE = 4;

const int PHIM_CTRL_C = 3;
const int PHIM_BACKSPACE = 8;
const int PHIM_ENTER_LF = 10;
const int PHIM_ENTER_CR = 13;
const int PHIM_CTRL_Z = 26;
const int PHIM_ESC = 27;
const int KY_TU_IN_DUOC_DAU = 32;
const int KY_TU_IN_DUOC_CUOI = 126;
const int KY_TU_DEL = 127;
const int PHIM_DAC_BIET_0 = 0;
const int PHIM_DAC_BIET_224 = 224;

const int MA_ANSI_DEN = 0;
const int MA_ANSI_DO = 1;
const int MA_ANSI_XANH_LA = 2;
const int MA_ANSI_VANG = 3;
const int MA_ANSI_XANH_DUONG = 4;
const int MA_ANSI_TIM = 5;
const int MA_ANSI_XANH_NGOC = 6;
const int MA_ANSI_TRANG = 7;

const int RONG_BANNER = 76;
const int RONG_MENU_TOI_THIEU = 46;
const int RONG_TIEU_DE_DEM = 8;
const int RONG_MUC_MENU_DEM = 10;
const int RONG_NHAN_MENU = 6;
const int SO_DONG_LOGO = 5;
const int DEM_O_BANG = 2;
const int HE_SO_CAN_GIUA = 2;
const size_t CHI_SO_DON_DAU_TIEN = 1;

const int SO_TRUONG_NGAY = 3;
const int SO_TRUONG_HANG_HOA = 7;
const int SO_TRUONG_TAI_KHOAN = 2;
const int SO_TRUONG_DON_HANG = 7;
const int SO_TRUONG_MUC_DON = 3;

enum ChiSoTruongNgay
{
	TRUONG_NGAY = 0,
	TRUONG_THANG = 1,
	TRUONG_NAM = 2
};

enum ChiSoTruongHangHoa
{
	TRUONG_HH_MA = 0,
	TRUONG_HH_TEN = 1,
	TRUONG_HH_NOI_SX = 2,
	TRUONG_HH_MAU = 3,
	TRUONG_HH_GIA = 4,
	TRUONG_HH_NGAY = 5,
	TRUONG_HH_SO_LUONG = 6
};

enum ChiSoTruongTaiKhoan
{
	TRUONG_TK_USER = 0,
	TRUONG_TK_MAT_KHAU = 1
};

enum ChiSoTruongDonHang
{
	TRUONG_DH_STT = 0,
	TRUONG_DH_TEN = 1,
	TRUONG_DH_DIA_CHI = 2,
	TRUONG_DH_SDT = 3,
	TRUONG_DH_NGAY = 4,
	TRUONG_DH_TONG_TIEN = 5,
	TRUONG_DH_CAC_MUC = 6
};

enum ChiSoTruongMucDon
{
	TRUONG_MUC_MA = 0,
	TRUONG_MUC_SO_LUONG = 1,
	TRUONG_MUC_THANH_TIEN = 2
};

#endif
