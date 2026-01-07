QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    vlsi_tsp/vlsi/ara238025.tsp \
    vlsi_tsp/vlsi/bby34656.tsp \
    vlsi_tsp/vlsi/bbz25234.tsp \
    vlsi_tsp/vlsi/bch2762.tsp \
    vlsi_tsp/vlsi/bck2217.tsp \
    vlsi_tsp/vlsi/bcl380.tsp \
    vlsi_tsp/vlsi/beg3293.tsp \
    vlsi_tsp/vlsi/bgb4355.tsp \
    vlsi_tsp/vlsi/bgd4396.tsp \
    vlsi_tsp/vlsi/bgf4475.tsp \
    vlsi_tsp/vlsi/bna56769.tsp \
    vlsi_tsp/vlsi/bnd7168.tsp \
    vlsi_tsp/vlsi/boa28924.tsp \
    vlsi_tsp/vlsi/bva2144.tsp \
    vlsi_tsp/vlsi/dan59296.tsp \
    vlsi_tsp/vlsi/dbj2924.tsp \
    vlsi_tsp/vlsi/dca1389.tsp \
    vlsi_tsp/vlsi/dcb2086.tsp \
    vlsi_tsp/vlsi/dcc1911.tsp \
    vlsi_tsp/vlsi/dea2382.tsp \
    vlsi_tsp/vlsi/dga9698.tsp \
    vlsi_tsp/vlsi/dhb3386.tsp \
    vlsi_tsp/vlsi/dja1436.tsp \
    vlsi_tsp/vlsi/djb2036.tsp \
    vlsi_tsp/vlsi/djc1785.tsp \
    vlsi_tsp/vlsi/dka1376.tsp \
    vlsi_tsp/vlsi/dkc3938.tsp \
    vlsi_tsp/vlsi/dkd1973.tsp \
    vlsi_tsp/vlsi/dke3097.tsp \
    vlsi_tsp/vlsi/dkf3954.tsp \
    vlsi_tsp/vlsi/dkg813.tsp \
    vlsi_tsp/vlsi/dlb3694.tsp \
    vlsi_tsp/vlsi/fdp3256.tsp \
    vlsi_tsp/vlsi/fea5557.tsp \
    vlsi_tsp/vlsi/fht47608.tsp \
    vlsi_tsp/vlsi/fjr3672.tsp \
    vlsi_tsp/vlsi/fjs3649.tsp \
    vlsi_tsp/vlsi/fma21553.tsp \
    vlsi_tsp/vlsi/fna52057.tsp \
    vlsi_tsp/vlsi/fnb1615.tsp \
    vlsi_tsp/vlsi/fnc19402.tsp \
    vlsi_tsp/vlsi/fqm5087.tsp \
    vlsi_tsp/vlsi/fra1488.tsp \
    vlsi_tsp/vlsi/frh19289.tsp \
    vlsi_tsp/vlsi/frv4410.tsp \
    vlsi_tsp/vlsi/fry33203.tsp \
    vlsi_tsp/vlsi/fyg28534.tsp \
    vlsi_tsp/vlsi/ics39603.tsp \
    vlsi_tsp/vlsi/icw1483.tsp \
    vlsi_tsp/vlsi/icx28698.tsp \
    vlsi_tsp/vlsi/ida8197.tsp \
    vlsi_tsp/vlsi/ido21215.tsp \
    vlsi_tsp/vlsi/ird29514.tsp \
    vlsi_tsp/vlsi/irw2802.tsp \
    vlsi_tsp/vlsi/irx28268.tsp \
    vlsi_tsp/vlsi/lap7454.tsp \
    vlsi_tsp/vlsi/ley2323.tsp \
    vlsi_tsp/vlsi/lim963.tsp \
    vlsi_tsp/vlsi/lra498378.tsp \
    vlsi_tsp/vlsi/lrb744710.tsp \
    vlsi_tsp/vlsi/lsb22777.tsp \
    vlsi_tsp/vlsi/lsm2854.tsp \
    vlsi_tsp/vlsi/lsn3119.tsp \
    vlsi_tsp/vlsi/lta3140.tsp \
    vlsi_tsp/vlsi/ltb3729.tsp \
    vlsi_tsp/vlsi/mlt2597.tsp \
    vlsi_tsp/vlsi/pba38478.tsp \
    vlsi_tsp/vlsi/pbd984.tsp \
    vlsi_tsp/vlsi/pbh30440.tsp \
    vlsi_tsp/vlsi/pbk411.tsp \
    vlsi_tsp/vlsi/pbl395.tsp \
    vlsi_tsp/vlsi/pbm436.tsp \
    vlsi_tsp/vlsi/pbn423.tsp \
    vlsi_tsp/vlsi/pds2566.tsp \
    vlsi_tsp/vlsi/pia3056.tsp \
    vlsi_tsp/vlsi/pjh17845.tsp \
    vlsi_tsp/vlsi/pka379.tsp \
    vlsi_tsp/vlsi/pma343.tsp \
    vlsi_tsp/vlsi/rbu737.tsp \
    vlsi_tsp/vlsi/rbv1583.tsp \
    vlsi_tsp/vlsi/rbw2481.tsp \
    vlsi_tsp/vlsi/rbx711.tsp \
    vlsi_tsp/vlsi/rby1599.tsp \
    vlsi_tsp/vlsi/rbz43748.tsp \
    vlsi_tsp/vlsi/sra104815.tsp \
    vlsi_tsp/vlsi/xia16928.tsp \
    vlsi_tsp/vlsi/xib32892.tsp \
    vlsi_tsp/vlsi/xit1083.tsp \
    vlsi_tsp/vlsi/xmc10150.tsp \
    vlsi_tsp/vlsi/xpr2308.tsp \
    vlsi_tsp/vlsi/xqc2175.tsp \
    vlsi_tsp/vlsi/xqd4966.tsp \
    vlsi_tsp/vlsi/xqe3891.tsp \
    vlsi_tsp/vlsi/xqf131.tsp \
    vlsi_tsp/vlsi/xqg237.tsp \
    vlsi_tsp/vlsi/xql662.tsp \
    vlsi_tsp/vlsi/xrb14233.tsp \
    vlsi_tsp/vlsi/xrh24104.tsp \
    vlsi_tsp/vlsi/xsc6880.tsp \
    vlsi_tsp/vlsi/xua3937.tsp \
    vlsi_tsp/vlsi/xva2993.tsp \
    vlsi_tsp/vlsi/xvb13584.tsp
