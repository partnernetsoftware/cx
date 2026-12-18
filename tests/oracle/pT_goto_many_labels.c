#include <stdio.h>

/* One function with 300 gotos and 300 labels: no fixed per-function limit. */
static int f(int k) {
    int acc = 0;
    if (k == 0) goto L0;
    if (k == 1) goto L1;
    if (k == 2) goto L2;
    if (k == 3) goto L3;
    if (k == 4) goto L4;
    if (k == 5) goto L5;
    if (k == 6) goto L6;
    if (k == 7) goto L7;
    if (k == 8) goto L8;
    if (k == 9) goto L9;
    if (k == 10) goto L10;
    if (k == 11) goto L11;
    if (k == 12) goto L12;
    if (k == 13) goto L13;
    if (k == 14) goto L14;
    if (k == 15) goto L15;
    if (k == 16) goto L16;
    if (k == 17) goto L17;
    if (k == 18) goto L18;
    if (k == 19) goto L19;
    if (k == 20) goto L20;
    if (k == 21) goto L21;
    if (k == 22) goto L22;
    if (k == 23) goto L23;
    if (k == 24) goto L24;
    if (k == 25) goto L25;
    if (k == 26) goto L26;
    if (k == 27) goto L27;
    if (k == 28) goto L28;
    if (k == 29) goto L29;
    if (k == 30) goto L30;
    if (k == 31) goto L31;
    if (k == 32) goto L32;
    if (k == 33) goto L33;
    if (k == 34) goto L34;
    if (k == 35) goto L35;
    if (k == 36) goto L36;
    if (k == 37) goto L37;
    if (k == 38) goto L38;
    if (k == 39) goto L39;
    if (k == 40) goto L40;
    if (k == 41) goto L41;
    if (k == 42) goto L42;
    if (k == 43) goto L43;
    if (k == 44) goto L44;
    if (k == 45) goto L45;
    if (k == 46) goto L46;
    if (k == 47) goto L47;
    if (k == 48) goto L48;
    if (k == 49) goto L49;
    if (k == 50) goto L50;
    if (k == 51) goto L51;
    if (k == 52) goto L52;
    if (k == 53) goto L53;
    if (k == 54) goto L54;
    if (k == 55) goto L55;
    if (k == 56) goto L56;
    if (k == 57) goto L57;
    if (k == 58) goto L58;
    if (k == 59) goto L59;
    if (k == 60) goto L60;
    if (k == 61) goto L61;
    if (k == 62) goto L62;
    if (k == 63) goto L63;
    if (k == 64) goto L64;
    if (k == 65) goto L65;
    if (k == 66) goto L66;
    if (k == 67) goto L67;
    if (k == 68) goto L68;
    if (k == 69) goto L69;
    if (k == 70) goto L70;
    if (k == 71) goto L71;
    if (k == 72) goto L72;
    if (k == 73) goto L73;
    if (k == 74) goto L74;
    if (k == 75) goto L75;
    if (k == 76) goto L76;
    if (k == 77) goto L77;
    if (k == 78) goto L78;
    if (k == 79) goto L79;
    if (k == 80) goto L80;
    if (k == 81) goto L81;
    if (k == 82) goto L82;
    if (k == 83) goto L83;
    if (k == 84) goto L84;
    if (k == 85) goto L85;
    if (k == 86) goto L86;
    if (k == 87) goto L87;
    if (k == 88) goto L88;
    if (k == 89) goto L89;
    if (k == 90) goto L90;
    if (k == 91) goto L91;
    if (k == 92) goto L92;
    if (k == 93) goto L93;
    if (k == 94) goto L94;
    if (k == 95) goto L95;
    if (k == 96) goto L96;
    if (k == 97) goto L97;
    if (k == 98) goto L98;
    if (k == 99) goto L99;
    if (k == 100) goto L100;
    if (k == 101) goto L101;
    if (k == 102) goto L102;
    if (k == 103) goto L103;
    if (k == 104) goto L104;
    if (k == 105) goto L105;
    if (k == 106) goto L106;
    if (k == 107) goto L107;
    if (k == 108) goto L108;
    if (k == 109) goto L109;
    if (k == 110) goto L110;
    if (k == 111) goto L111;
    if (k == 112) goto L112;
    if (k == 113) goto L113;
    if (k == 114) goto L114;
    if (k == 115) goto L115;
    if (k == 116) goto L116;
    if (k == 117) goto L117;
    if (k == 118) goto L118;
    if (k == 119) goto L119;
    if (k == 120) goto L120;
    if (k == 121) goto L121;
    if (k == 122) goto L122;
    if (k == 123) goto L123;
    if (k == 124) goto L124;
    if (k == 125) goto L125;
    if (k == 126) goto L126;
    if (k == 127) goto L127;
    if (k == 128) goto L128;
    if (k == 129) goto L129;
    if (k == 130) goto L130;
    if (k == 131) goto L131;
    if (k == 132) goto L132;
    if (k == 133) goto L133;
    if (k == 134) goto L134;
    if (k == 135) goto L135;
    if (k == 136) goto L136;
    if (k == 137) goto L137;
    if (k == 138) goto L138;
    if (k == 139) goto L139;
    if (k == 140) goto L140;
    if (k == 141) goto L141;
    if (k == 142) goto L142;
    if (k == 143) goto L143;
    if (k == 144) goto L144;
    if (k == 145) goto L145;
    if (k == 146) goto L146;
    if (k == 147) goto L147;
    if (k == 148) goto L148;
    if (k == 149) goto L149;
    if (k == 150) goto L150;
    if (k == 151) goto L151;
    if (k == 152) goto L152;
    if (k == 153) goto L153;
    if (k == 154) goto L154;
    if (k == 155) goto L155;
    if (k == 156) goto L156;
    if (k == 157) goto L157;
    if (k == 158) goto L158;
    if (k == 159) goto L159;
    if (k == 160) goto L160;
    if (k == 161) goto L161;
    if (k == 162) goto L162;
    if (k == 163) goto L163;
    if (k == 164) goto L164;
    if (k == 165) goto L165;
    if (k == 166) goto L166;
    if (k == 167) goto L167;
    if (k == 168) goto L168;
    if (k == 169) goto L169;
    if (k == 170) goto L170;
    if (k == 171) goto L171;
    if (k == 172) goto L172;
    if (k == 173) goto L173;
    if (k == 174) goto L174;
    if (k == 175) goto L175;
    if (k == 176) goto L176;
    if (k == 177) goto L177;
    if (k == 178) goto L178;
    if (k == 179) goto L179;
    if (k == 180) goto L180;
    if (k == 181) goto L181;
    if (k == 182) goto L182;
    if (k == 183) goto L183;
    if (k == 184) goto L184;
    if (k == 185) goto L185;
    if (k == 186) goto L186;
    if (k == 187) goto L187;
    if (k == 188) goto L188;
    if (k == 189) goto L189;
    if (k == 190) goto L190;
    if (k == 191) goto L191;
    if (k == 192) goto L192;
    if (k == 193) goto L193;
    if (k == 194) goto L194;
    if (k == 195) goto L195;
    if (k == 196) goto L196;
    if (k == 197) goto L197;
    if (k == 198) goto L198;
    if (k == 199) goto L199;
    if (k == 200) goto L200;
    if (k == 201) goto L201;
    if (k == 202) goto L202;
    if (k == 203) goto L203;
    if (k == 204) goto L204;
    if (k == 205) goto L205;
    if (k == 206) goto L206;
    if (k == 207) goto L207;
    if (k == 208) goto L208;
    if (k == 209) goto L209;
    if (k == 210) goto L210;
    if (k == 211) goto L211;
    if (k == 212) goto L212;
    if (k == 213) goto L213;
    if (k == 214) goto L214;
    if (k == 215) goto L215;
    if (k == 216) goto L216;
    if (k == 217) goto L217;
    if (k == 218) goto L218;
    if (k == 219) goto L219;
    if (k == 220) goto L220;
    if (k == 221) goto L221;
    if (k == 222) goto L222;
    if (k == 223) goto L223;
    if (k == 224) goto L224;
    if (k == 225) goto L225;
    if (k == 226) goto L226;
    if (k == 227) goto L227;
    if (k == 228) goto L228;
    if (k == 229) goto L229;
    if (k == 230) goto L230;
    if (k == 231) goto L231;
    if (k == 232) goto L232;
    if (k == 233) goto L233;
    if (k == 234) goto L234;
    if (k == 235) goto L235;
    if (k == 236) goto L236;
    if (k == 237) goto L237;
    if (k == 238) goto L238;
    if (k == 239) goto L239;
    if (k == 240) goto L240;
    if (k == 241) goto L241;
    if (k == 242) goto L242;
    if (k == 243) goto L243;
    if (k == 244) goto L244;
    if (k == 245) goto L245;
    if (k == 246) goto L246;
    if (k == 247) goto L247;
    if (k == 248) goto L248;
    if (k == 249) goto L249;
    if (k == 250) goto L250;
    if (k == 251) goto L251;
    if (k == 252) goto L252;
    if (k == 253) goto L253;
    if (k == 254) goto L254;
    if (k == 255) goto L255;
    if (k == 256) goto L256;
    if (k == 257) goto L257;
    if (k == 258) goto L258;
    if (k == 259) goto L259;
    if (k == 260) goto L260;
    if (k == 261) goto L261;
    if (k == 262) goto L262;
    if (k == 263) goto L263;
    if (k == 264) goto L264;
    if (k == 265) goto L265;
    if (k == 266) goto L266;
    if (k == 267) goto L267;
    if (k == 268) goto L268;
    if (k == 269) goto L269;
    if (k == 270) goto L270;
    if (k == 271) goto L271;
    if (k == 272) goto L272;
    if (k == 273) goto L273;
    if (k == 274) goto L274;
    if (k == 275) goto L275;
    if (k == 276) goto L276;
    if (k == 277) goto L277;
    if (k == 278) goto L278;
    if (k == 279) goto L279;
    if (k == 280) goto L280;
    if (k == 281) goto L281;
    if (k == 282) goto L282;
    if (k == 283) goto L283;
    if (k == 284) goto L284;
    if (k == 285) goto L285;
    if (k == 286) goto L286;
    if (k == 287) goto L287;
    if (k == 288) goto L288;
    if (k == 289) goto L289;
    if (k == 290) goto L290;
    if (k == 291) goto L291;
    if (k == 292) goto L292;
    if (k == 293) goto L293;
    if (k == 294) goto L294;
    if (k == 295) goto L295;
    if (k == 296) goto L296;
    if (k == 297) goto L297;
    if (k == 298) goto L298;
    if (k == 299) goto L299;
    goto done;
L0:
    acc += 0;
    goto done;
L1:
    acc += 1;
    goto done;
L2:
    acc += 2;
    goto done;
L3:
    acc += 3;
    goto done;
L4:
    acc += 4;
    goto done;
L5:
    acc += 5;
    goto done;
L6:
    acc += 6;
    goto done;
L7:
    acc += 7;
    goto done;
L8:
    acc += 8;
    goto done;
L9:
    acc += 9;
    goto done;
L10:
    acc += 10;
    goto done;
L11:
    acc += 11;
    goto done;
L12:
    acc += 12;
    goto done;
L13:
    acc += 13;
    goto done;
L14:
    acc += 14;
    goto done;
L15:
    acc += 15;
    goto done;
L16:
    acc += 16;
    goto done;
L17:
    acc += 17;
    goto done;
L18:
    acc += 18;
    goto done;
L19:
    acc += 19;
    goto done;
L20:
    acc += 20;
    goto done;
L21:
    acc += 21;
    goto done;
L22:
    acc += 22;
    goto done;
L23:
    acc += 23;
    goto done;
L24:
    acc += 24;
    goto done;
L25:
    acc += 25;
    goto done;
L26:
    acc += 26;
    goto done;
L27:
    acc += 27;
    goto done;
L28:
    acc += 28;
    goto done;
L29:
    acc += 29;
    goto done;
L30:
    acc += 30;
    goto done;
L31:
    acc += 31;
    goto done;
L32:
    acc += 32;
    goto done;
L33:
    acc += 33;
    goto done;
L34:
    acc += 34;
    goto done;
L35:
    acc += 35;
    goto done;
L36:
    acc += 36;
    goto done;
L37:
    acc += 37;
    goto done;
L38:
    acc += 38;
    goto done;
L39:
    acc += 39;
    goto done;
L40:
    acc += 40;
    goto done;
L41:
    acc += 41;
    goto done;
L42:
    acc += 42;
    goto done;
L43:
    acc += 43;
    goto done;
L44:
    acc += 44;
    goto done;
L45:
    acc += 45;
    goto done;
L46:
    acc += 46;
    goto done;
L47:
    acc += 47;
    goto done;
L48:
    acc += 48;
    goto done;
L49:
    acc += 49;
    goto done;
L50:
    acc += 50;
    goto done;
L51:
    acc += 51;
    goto done;
L52:
    acc += 52;
    goto done;
L53:
    acc += 53;
    goto done;
L54:
    acc += 54;
    goto done;
L55:
    acc += 55;
    goto done;
L56:
    acc += 56;
    goto done;
L57:
    acc += 57;
    goto done;
L58:
    acc += 58;
    goto done;
L59:
    acc += 59;
    goto done;
L60:
    acc += 60;
    goto done;
L61:
    acc += 61;
    goto done;
L62:
    acc += 62;
    goto done;
L63:
    acc += 63;
    goto done;
L64:
    acc += 64;
    goto done;
L65:
    acc += 65;
    goto done;
L66:
    acc += 66;
    goto done;
L67:
    acc += 67;
    goto done;
L68:
    acc += 68;
    goto done;
L69:
    acc += 69;
    goto done;
L70:
    acc += 70;
    goto done;
L71:
    acc += 71;
    goto done;
L72:
    acc += 72;
    goto done;
L73:
    acc += 73;
    goto done;
L74:
    acc += 74;
    goto done;
L75:
    acc += 75;
    goto done;
L76:
    acc += 76;
    goto done;
L77:
    acc += 77;
    goto done;
L78:
    acc += 78;
    goto done;
L79:
    acc += 79;
    goto done;
L80:
    acc += 80;
    goto done;
L81:
    acc += 81;
    goto done;
L82:
    acc += 82;
    goto done;
L83:
    acc += 83;
    goto done;
L84:
    acc += 84;
    goto done;
L85:
    acc += 85;
    goto done;
L86:
    acc += 86;
    goto done;
L87:
    acc += 87;
    goto done;
L88:
    acc += 88;
    goto done;
L89:
    acc += 89;
    goto done;
L90:
    acc += 90;
    goto done;
L91:
    acc += 91;
    goto done;
L92:
    acc += 92;
    goto done;
L93:
    acc += 93;
    goto done;
L94:
    acc += 94;
    goto done;
L95:
    acc += 95;
    goto done;
L96:
    acc += 96;
    goto done;
L97:
    acc += 97;
    goto done;
L98:
    acc += 98;
    goto done;
L99:
    acc += 99;
    goto done;
L100:
    acc += 100;
    goto done;
L101:
    acc += 101;
    goto done;
L102:
    acc += 102;
    goto done;
L103:
    acc += 103;
    goto done;
L104:
    acc += 104;
    goto done;
L105:
    acc += 105;
    goto done;
L106:
    acc += 106;
    goto done;
L107:
    acc += 107;
    goto done;
L108:
    acc += 108;
    goto done;
L109:
    acc += 109;
    goto done;
L110:
    acc += 110;
    goto done;
L111:
    acc += 111;
    goto done;
L112:
    acc += 112;
    goto done;
L113:
    acc += 113;
    goto done;
L114:
    acc += 114;
    goto done;
L115:
    acc += 115;
    goto done;
L116:
    acc += 116;
    goto done;
L117:
    acc += 117;
    goto done;
L118:
    acc += 118;
    goto done;
L119:
    acc += 119;
    goto done;
L120:
    acc += 120;
    goto done;
L121:
    acc += 121;
    goto done;
L122:
    acc += 122;
    goto done;
L123:
    acc += 123;
    goto done;
L124:
    acc += 124;
    goto done;
L125:
    acc += 125;
    goto done;
L126:
    acc += 126;
    goto done;
L127:
    acc += 127;
    goto done;
L128:
    acc += 128;
    goto done;
L129:
    acc += 129;
    goto done;
L130:
    acc += 130;
    goto done;
L131:
    acc += 131;
    goto done;
L132:
    acc += 132;
    goto done;
L133:
    acc += 133;
    goto done;
L134:
    acc += 134;
    goto done;
L135:
    acc += 135;
    goto done;
L136:
    acc += 136;
    goto done;
L137:
    acc += 137;
    goto done;
L138:
    acc += 138;
    goto done;
L139:
    acc += 139;
    goto done;
L140:
    acc += 140;
    goto done;
L141:
    acc += 141;
    goto done;
L142:
    acc += 142;
    goto done;
L143:
    acc += 143;
    goto done;
L144:
    acc += 144;
    goto done;
L145:
    acc += 145;
    goto done;
L146:
    acc += 146;
    goto done;
L147:
    acc += 147;
    goto done;
L148:
    acc += 148;
    goto done;
L149:
    acc += 149;
    goto done;
L150:
    acc += 150;
    goto done;
L151:
    acc += 151;
    goto done;
L152:
    acc += 152;
    goto done;
L153:
    acc += 153;
    goto done;
L154:
    acc += 154;
    goto done;
L155:
    acc += 155;
    goto done;
L156:
    acc += 156;
    goto done;
L157:
    acc += 157;
    goto done;
L158:
    acc += 158;
    goto done;
L159:
    acc += 159;
    goto done;
L160:
    acc += 160;
    goto done;
L161:
    acc += 161;
    goto done;
L162:
    acc += 162;
    goto done;
L163:
    acc += 163;
    goto done;
L164:
    acc += 164;
    goto done;
L165:
    acc += 165;
    goto done;
L166:
    acc += 166;
    goto done;
L167:
    acc += 167;
    goto done;
L168:
    acc += 168;
    goto done;
L169:
    acc += 169;
    goto done;
L170:
    acc += 170;
    goto done;
L171:
    acc += 171;
    goto done;
L172:
    acc += 172;
    goto done;
L173:
    acc += 173;
    goto done;
L174:
    acc += 174;
    goto done;
L175:
    acc += 175;
    goto done;
L176:
    acc += 176;
    goto done;
L177:
    acc += 177;
    goto done;
L178:
    acc += 178;
    goto done;
L179:
    acc += 179;
    goto done;
L180:
    acc += 180;
    goto done;
L181:
    acc += 181;
    goto done;
L182:
    acc += 182;
    goto done;
L183:
    acc += 183;
    goto done;
L184:
    acc += 184;
    goto done;
L185:
    acc += 185;
    goto done;
L186:
    acc += 186;
    goto done;
L187:
    acc += 187;
    goto done;
L188:
    acc += 188;
    goto done;
L189:
    acc += 189;
    goto done;
L190:
    acc += 190;
    goto done;
L191:
    acc += 191;
    goto done;
L192:
    acc += 192;
    goto done;
L193:
    acc += 193;
    goto done;
L194:
    acc += 194;
    goto done;
L195:
    acc += 195;
    goto done;
L196:
    acc += 196;
    goto done;
L197:
    acc += 197;
    goto done;
L198:
    acc += 198;
    goto done;
L199:
    acc += 199;
    goto done;
L200:
    acc += 200;
    goto done;
L201:
    acc += 201;
    goto done;
L202:
    acc += 202;
    goto done;
L203:
    acc += 203;
    goto done;
L204:
    acc += 204;
    goto done;
L205:
    acc += 205;
    goto done;
L206:
    acc += 206;
    goto done;
L207:
    acc += 207;
    goto done;
L208:
    acc += 208;
    goto done;
L209:
    acc += 209;
    goto done;
L210:
    acc += 210;
    goto done;
L211:
    acc += 211;
    goto done;
L212:
    acc += 212;
    goto done;
L213:
    acc += 213;
    goto done;
L214:
    acc += 214;
    goto done;
L215:
    acc += 215;
    goto done;
L216:
    acc += 216;
    goto done;
L217:
    acc += 217;
    goto done;
L218:
    acc += 218;
    goto done;
L219:
    acc += 219;
    goto done;
L220:
    acc += 220;
    goto done;
L221:
    acc += 221;
    goto done;
L222:
    acc += 222;
    goto done;
L223:
    acc += 223;
    goto done;
L224:
    acc += 224;
    goto done;
L225:
    acc += 225;
    goto done;
L226:
    acc += 226;
    goto done;
L227:
    acc += 227;
    goto done;
L228:
    acc += 228;
    goto done;
L229:
    acc += 229;
    goto done;
L230:
    acc += 230;
    goto done;
L231:
    acc += 231;
    goto done;
L232:
    acc += 232;
    goto done;
L233:
    acc += 233;
    goto done;
L234:
    acc += 234;
    goto done;
L235:
    acc += 235;
    goto done;
L236:
    acc += 236;
    goto done;
L237:
    acc += 237;
    goto done;
L238:
    acc += 238;
    goto done;
L239:
    acc += 239;
    goto done;
L240:
    acc += 240;
    goto done;
L241:
    acc += 241;
    goto done;
L242:
    acc += 242;
    goto done;
L243:
    acc += 243;
    goto done;
L244:
    acc += 244;
    goto done;
L245:
    acc += 245;
    goto done;
L246:
    acc += 246;
    goto done;
L247:
    acc += 247;
    goto done;
L248:
    acc += 248;
    goto done;
L249:
    acc += 249;
    goto done;
L250:
    acc += 250;
    goto done;
L251:
    acc += 251;
    goto done;
L252:
    acc += 252;
    goto done;
L253:
    acc += 253;
    goto done;
L254:
    acc += 254;
    goto done;
L255:
    acc += 255;
    goto done;
L256:
    acc += 256;
    goto done;
L257:
    acc += 257;
    goto done;
L258:
    acc += 258;
    goto done;
L259:
    acc += 259;
    goto done;
L260:
    acc += 260;
    goto done;
L261:
    acc += 261;
    goto done;
L262:
    acc += 262;
    goto done;
L263:
    acc += 263;
    goto done;
L264:
    acc += 264;
    goto done;
L265:
    acc += 265;
    goto done;
L266:
    acc += 266;
    goto done;
L267:
    acc += 267;
    goto done;
L268:
    acc += 268;
    goto done;
L269:
    acc += 269;
    goto done;
L270:
    acc += 270;
    goto done;
L271:
    acc += 271;
    goto done;
L272:
    acc += 272;
    goto done;
L273:
    acc += 273;
    goto done;
L274:
    acc += 274;
    goto done;
L275:
    acc += 275;
    goto done;
L276:
    acc += 276;
    goto done;
L277:
    acc += 277;
    goto done;
L278:
    acc += 278;
    goto done;
L279:
    acc += 279;
    goto done;
L280:
    acc += 280;
    goto done;
L281:
    acc += 281;
    goto done;
L282:
    acc += 282;
    goto done;
L283:
    acc += 283;
    goto done;
L284:
    acc += 284;
    goto done;
L285:
    acc += 285;
    goto done;
L286:
    acc += 286;
    goto done;
L287:
    acc += 287;
    goto done;
L288:
    acc += 288;
    goto done;
L289:
    acc += 289;
    goto done;
L290:
    acc += 290;
    goto done;
L291:
    acc += 291;
    goto done;
L292:
    acc += 292;
    goto done;
L293:
    acc += 293;
    goto done;
L294:
    acc += 294;
    goto done;
L295:
    acc += 295;
    goto done;
L296:
    acc += 296;
    goto done;
L297:
    acc += 297;
    goto done;
L298:
    acc += 298;
    goto done;
L299:
    acc += 299;
    goto done;
done:
    return acc;
}

int main(void) {
    long s = 0;
    for (int i = 0; i < 300; i++) s += f(i);
    printf("%ld %d\n", s, f(299));
    return 0;
}
