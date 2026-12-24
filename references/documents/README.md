# Stored published sources

Full copies of the published patents, papers, technical reports, manuals and white papers that [../published-sources.md](published-sources.md) cites for the O2 graphics and media chips. They are third-party documents kept here so a reader does not depend on a link that may vanish. Each entry in published-sources.md gives the in-repo path and the SHA-256 of its copy.

Layout: `specs/` for the chip specifications (CRIME, GBE, MACE, VICE); `patents/` by US patent number; `papers/` for conference and journal papers and slide decks; `reports/` for SGI technical reports, white papers, product guides and option data sheets, plus the web pages and posts cited beside them; `manuals/` for SGI manuals, named by document number.

Documents that the `references/code/sgi-docs` submodule already holds (six IRIS GL manuals and a format note, no hardware documents) are not repeated; cite `references/code/sgi-docs/` for those.

Each copy is the file as fetched from the URL below, checked against its SHA-256. The two part-numbered manuals come from a mirror of the former SGI technical publications site, whose original address no longer answers, and the 1997 product guide has no recorded address. A copy that was not on its original host any more comes from the Wayback Machine capture named in the URL.

| File | Size (bytes) | SHA-256 | Fetched from |
|---|---|---|---|
| [papers/akeley93-realityengine-graphics.pdf](papers/akeley93-realityengine-graphics.pdf) | 192627 | `76b3bf10b66d0e8ee4f03971a7ecfa6540bfc919c58afce8e37062e5d3b08e71` | https://cseweb.ucsd.edu/~ravir/6160-fall04/papers/p109-akeley.pdf |
| [papers/kilgard97-realizing-opengl.pdf](papers/kilgard97-realizing-opengl.pdf) | 1656493 | `c568a0eaabffc399c548c18f9a768a4d3156def7a6ab548cbae1cccdfffa26c3` | https://dl.acm.org/doi/10.1145/258694.258711 |
| [patents/US5490240.pdf](patents/US5490240.pdf) | 1657930 | `5a458b3d356fdde064a1cd1a323a0b8aa1ec17be2f8986df59073bad199fa3cf` | https://patentimages.storage.googleapis.com/pdfs/US5490240.pdf |
| [patents/US5528738.pdf](patents/US5528738.pdf) | 1723578 | `cb47d3ef58cce10ba21f6dff92fad75aaa5f2e227efd5dc26441acfc71774145` | https://patentimages.storage.googleapis.com/pdfs/US5528738.pdf |
| [patents/US5581680.pdf](patents/US5581680.pdf) | 1591000 | `e5e877440c75a70d7867cf9e8f76df553548703e5123d59aabbf2b51056b4c26` | https://patentimages.storage.googleapis.com/pdfs/US5581680.pdf |
| [patents/US6104417.pdf](patents/US6104417.pdf) | 1501692 | `4765de14ef12d18e9e4774060db4281f0e64932f7bc381f4bcaf32d002f6d874` | https://patentimages.storage.googleapis.com/pdfs/US6104417.pdf |
| [reports/o2-digital-media-whitepaper.pdf](reports/o2-digital-media-whitepaper.pdf) | 159855 | `53aeaa0f9578b9dea07189b973fc2c97363a15ddbf6b483bad1405eac523d18a` | https://web.archive.org/web/20120824123424id_/http://www.sgidepot.co.uk:80/o2/o2dm.pdf |
| [reports/o2-technical-report-1.0.pdf](reports/o2-technical-report-1.0.pdf) | 287025 | `c0fad6ac1e1c982454c3b867c719bd6e62ef171cd0caa46f04ff2afc42c714ee` | https://bukosek.si/hardware/collection/sgi-o2/o2-tech-report.pdf |
| [reports/o2-unified-memory-architecture.pdf](reports/o2-unified-memory-architecture.pdf) | 47131 | `984d35ab1ae7c3d74823bc90776d71541d177ce42f76eef13c35d750964ed395` | http://www.sgidepot.co.uk/o2/1352.pdf |
| [specs/crime-1.5-specification.pdf](specs/crime-1.5-specification.pdf) | 2194162 | `5420aa06a28f0a696e79512b03bf7cc9ebd5f0bbcd432ac2c79daaa9bf48c925` | https://bukosek.si/hardware/collection/sgi-o2/o2-CRIME-spec.pdf |
| [specs/gbe-specification.pdf](specs/gbe-specification.pdf) | 298616 | `cc9e14e1a70d03eabd35ef27aa96a810c4c17840ecedb7a6bf9883cef3a527e7` | https://bukosek.si/hardware/collection/sgi-o2/o2-GBE-spec.pdf |
| [specs/mace-2.0-specification.pdf](specs/mace-2.0-specification.pdf) PDF pages 50, 67, 77, 85-119, 134-137 reprint SGI source code (driver or sample code), so clean-room implementers skip them; PDF pages 144-146 may contain source, so treat them as source. | 500262 | `ecbb68807837ee71dffe6296331f6477f7b0990a4d459f9ec4e6e0d15cd748aa` | https://bukosek.si/hardware/collection/sgi-o2/o2-MACE-spec.pdf |
| [specs/vice-design-specification-099-0123-003.pdf](specs/vice-design-specification-099-0123-003.pdf) | 927185 | `c67e6ec6655b3682b3eaa2cb973236764d8c37ff03defa85eb3ebc6eaddaf804` | https://bukosek.si/hardware/collection/sgi-o2/o2-VICE-spec.pdf |
| [manuals/hardware-developers-handbook-2.0.pdf](manuals/hardware-developers-handbook-2.0.pdf) | 5942934 | `3da04c67414ac5794a1f04cb4a207e68919db25d10f518c9b599adb7a3805d8d` | https://ftp.jurassic.nl/pub/irix/doc/devel/hardware_developer_handbook_2.0.pdf |
| [manuals/007-3275-002.pdf](manuals/007-3275-002.pdf) | 17295458 | `835ef14519a633274439fe8531f3ce97162c00426366fb9153586ecfb3d531ae` | https://techpubs.sgi.com/library/manuals/3000/007-3275-002/pdf/007-3275-002.pdf (the SGI technical publications library, mirrored) |
| [manuals/007-3275-003.pdf](manuals/007-3275-003.pdf) | 17714905 | `65e260baa1657f1278624cc9abbfa96fca4e739f1c4151bb79e31e398e3648bc` | https://techpubs.sgi.com/library/manuals/3000/007-3275-003/pdf/007-3275-003.pdf (the SGI technical publications library, mirrored) |
| [reports/o2-product-guide-1067.pdf](reports/o2-product-guide-1067.pdf) | 611152 | `7cefac3d991f4b81280de3133d91388595a5e82bb7bc2bb932d0d37b881cef80` | not recorded; an SGI product guide dated January 1997 |
| [reports/o2-digital-video-option-1570.pdf](reports/o2-digital-video-option-1570.pdf) | 234245 | `9d38a5ae4e412369e70d1c4ce3602ad51af887960769b2ee9f77fa431e874bef` | https://web.archive.org/web/20120824124228id_/http://www.sgidepot.co.uk:80/o2/1570.pdf |
| [reports/o2-dual-display-option-2019.pdf](reports/o2-dual-display-option-2019.pdf) | 256727 | `b34172e37ae5478f5a68e72a858cef978508a5e9d472781878f88c4e1416fcfd` | https://web.archive.org/web/20120824124232id_/http://www.sgidepot.co.uk:80/o2/2019.pdf |
| [reports/sgidepot-melting-the-ice.html](reports/sgidepot-melting-the-ice.html) | 11558 | `681568fe8c57fe117e309051ab170b83e6b01f8b5a8c785716a7e93cc2c07ad9` | http://www.sgidepot.co.uk/ice.html |
| [reports/o2-imaging-techniques-usenet-2002.txt](reports/o2-imaging-techniques-usenet-2002.txt) | 8041 | `1bc0f9592e99d05b732c81776364c2bf4c01e5c8dbabe64d130333ff1ad7e3a6` | http://www.sgidepot.co.uk/o2hwimaging.txt |
| [reports/lurkertech-mvp-video-input-notes.html](reports/lurkertech-mvp-video-input-notes.html) | 18813 | `dd627b499600eef977c2cd8cc356aef12e964f7274260be405e0f3830bfe7b52` | https://www.siliconbunny.com/mirrors/www.lurkertech.com/lg/mvp.html |
