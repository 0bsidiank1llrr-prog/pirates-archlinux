// NUMERICAL DESIGN LIMITED PROPRIETARY INFORMATION
//
// This software is supplied under the terms of a license agreement or
// nondisclosure agreement with Numerical Design Limited and may not 
// be copied or disclosed except in accordance with the terms of that 
// agreement.
//
//      Copyright (c) 1996-2005 Numerical Design Limited.
//      All Rights Reserved.
//
// Numerical Design Limited, Chapel Hill, North Carolina 27514
// http://www.ndl.com
//
//---------------------------------------------------------------------------

#include "NiMatrix3.h"
#include "NiRTLib.h"

#if !defined(_WIN32)

const NiMatrix3 NiMatrix3::ZERO(
    NiPoint3(0.0f, 0.0f, 0.0f),
    NiPoint3(0.0f, 0.0f, 0.0f),
    NiPoint3(0.0f, 0.0f, 0.0f));

const NiMatrix3 NiMatrix3::IDENTITY(
    NiPoint3(1.0f, 0.0f, 0.0f),
    NiPoint3(0.0f, 1.0f, 0.0f),
    NiPoint3(0.0f, 0.0f, 1.0f));

//---------------------------------------------------------------------------
NiMatrix3::NiMatrix3 (const NiPoint3& col0, const NiPoint3& col1, 
    const NiPoint3& col2 )
{
    m_pEntry[0].SetVector(col0);
    m_pEntry[1].SetVector(col1);
    m_pEntry[2].SetVector(col2);
}

//---------------------------------------------------------------------------
void NiMatrix3::MakeIdentity ()
{
    MakeZero();
    m_pEntry[0].SetX(1.0f);
    m_pEntry[1].SetY(1.0f);
    m_pEntry[2].SetZ(1.0f);
}
//---------------------------------------------------------------------------
void NiMatrix3::MakeDiagonal (float fDiag0, float fDiag1, float fDiag2)
{
    MakeZero();
    m_pEntry[0].SetX(fDiag0);
    m_pEntry[1].SetY(fDiag1);
    m_pEntry[2].SetZ(fDiag2);
}
//---------------------------------------------------------------------------
void NiMatrix3::MakeXRotation (float fAngle)
{
    float cs = NiCos(fAngle);
    float sn = NiSin(fAngle);
    
    m_pEntry[0].SetVector(1.0f, 0.0f, 0.0f);
    m_pEntry[1].SetVector(0.0f, cs, -sn);
    m_pEntry[2].SetVector(0.0f, sn, cs);
}
//---------------------------------------------------------------------------
void NiMatrix3::MakeYRotation (float fAngle)
{
    float cs = NiCos(fAngle);
    float sn = NiSin(fAngle);

    m_pEntry[0].SetVector(cs, 0.0f, sn);
    m_pEntry[1].SetVector(0.0f, 1.0f, 0.0f);
    m_pEntry[2].SetVector(-sn, 0.0f, cs);
}
//---------------------------------------------------------------------------
void NiMatrix3::MakeZRotation (float fAngle)
{
    float cs = NiCos(fAngle);
    float sn = NiSin(fAngle);

    m_pEntry[0].SetVector(cs, -sn, 0.0f);
    m_pEntry[1].SetVector(sn, cs, 0.0f);
    m_pEntry[2].SetVector(0.0f, 0.0f, 1.0f);
}
//---------------------------------------------------------------------------
void NiMatrix3::MakeRotation (float fAngle, float x, float y, float z)
{
    float cs = NiCos(fAngle);
    float sn = NiSin(fAngle);
    float omcs = 1.0f-cs;
    float x2 = x*x;
    float y2 = y*y;
    float z2 = z*z;
    float xym = x*y*omcs;
    float xzm = x*z*omcs;
    float yzm = y*z*omcs;
    float xsin = x*sn;
    float ysin = y*sn;
    float zsin = z*sn;
    
    m_pEntry[0].SetVector(x2*omcs+cs, xym-zsin, xzm+ysin);
    m_pEntry[1].SetVector(xym+zsin, y2*omcs+cs, yzm-xsin);
    m_pEntry[2].SetVector(xzm-ysin, yzm+xsin, z2*omcs+cs);
}
//---------------------------------------------------------------------------
bool NiMatrix3::operator== (const NiMatrix3& mat) const
{
    return
        (m_pEntry[0] == mat.m_pEntry[0]) &&
        (m_pEntry[1] == mat.m_pEntry[1]) &&
        (m_pEntry[2] == mat.m_pEntry[2]);
}
//---------------------------------------------------------------------------
NiMatrix3 NiMatrix3::operator+ (const NiMatrix3& mat) const
{
    NiMatrix3 result;

    result.m_pEntry[0] = m_pEntry[0] + mat.m_pEntry[0];
    result.m_pEntry[1] = m_pEntry[1] + mat.m_pEntry[1];
    result.m_pEntry[2] = m_pEntry[2] + mat.m_pEntry[2];

    return result;
}
//---------------------------------------------------------------------------
NiMatrix3 NiMatrix3::operator- (const NiMatrix3& mat) const
{
    NiMatrix3 result;

    result.m_pEntry[0] = m_pEntry[0] - mat.m_pEntry[0];
    result.m_pEntry[1] = m_pEntry[1] - mat.m_pEntry[1];
    result.m_pEntry[2] = m_pEntry[2] - mat.m_pEntry[2];

    return result;
}
//---------------------------------------------------------------------------
NiMatrix3 NiMatrix3::operator* (const NiMatrix3& mat) const
{
    NiMatrix3 prd;

    asm __volatile__("
        #  Load matrix 1
        LQC2            vf1,    0x00(%0)        # VF1 = mat1 col0
        LQC2            vf2,    0x10(%0)        # VF2 = mat1 col1
        LQC2            vf3,    0x20(%0)        # VF3 = mat1 col2
        #  Load matrix 2
        LQC2            vf4,    0x00(%1)        # VF4 = mat2 col0
        LQC2            vf5,    0x10(%1)        # VF5 = mat2 col1
        LQC2            vf6,    0x20(%1)        # VF6 = mat2 col2
        
        #               MATRIX A                         MATRIX B
        #          W     Z     Y     X              W     Z     Y     X      
        #       -------------------------        -------------------------  
        #  VF1  |  0  | A20 | A10 | A00 |   VF4  |  0  | B20 | B10 | B00 |   
        #  VF2  |  0  | A21 | A11 | A01 |   VF5  |  0  | B21 | B11 | B01 |   
        #  VF3  |  0  | A22 | A12 | A02 |   VF6  |  0  | B22 | B12 | B02 |   
        #       -------------------------        -------------------------  
          
        # Do the mult/add
        VMULAx.xyzw     ACC,    vf1,    vf4     # ACC  = A20B00,A10B00,A00B00
        VMADDAy.xyzw    ACC,    vf2,    vf4     # ACC += A21B10,A11B10,A01B10
        VMADDz.xyzw     vf7,    vf3,    vf4     # VF7 += A22B20,A12B20,A02B20
        # Do the mult/add
        VMULAx.xyzw     ACC,    vf1,    vf5     # ACC  = A20B01,A10B01,A00B01
        VMADDAy.xyzw    ACC,    vf2,    vf5     # ACC += A21B11,A11B11,A01B11
        VMADDz.xyzw     vf8,    vf3,    vf5     # VF8 += A22B21,A12B21,A02B21
        # Do the mult/add
        VMULAx.xyzw     ACC,    vf1,    vf6     # ACC  = A20B02,A10B02,A00B02
        VMADDAy.xyzw    ACC,    vf2,    vf6     # ACC += A21B12,A11B12,A01B12
        VMADDz.xyzw     vf9,    vf3,    vf6     # VF9 += A22B22,A12B22,A02B22
   #       W           Z                    Y                    X
   #     --------------------------------------------------------------------
   #   7 | 0 |A20B00+A21B10+A22B20|A10B00+A11B10+A12B20|A00B00+A01B10+A02B20|
   #     --------------------------------------------------------------------
   #   8 | 0 |A20B01+A21B11+A22B21|A10B01+A11B11+A12B21|A00B01+A01B11+A02B21|
   #     --------------------------------------------------------------------
   #   9 | 0 |A20B02+A21B12+A22B22|A10B02+A11B12+A12B22|A00B02+A01B12+A02B22|
   #     --------------------------------------------------------------------
        #  Store the result
        SQC2            vf7,    0x00(%2)
        SQC2            vf8,    0x10(%2)
        SQC2            vf9,    0x20(%2)
    ": 
     : "r" (this), "r" (&mat), "r" (&prd)
    );

    return prd;
}
//---------------------------------------------------------------------------
NiMatrix3 NiMatrix3::operator* (float fScalar) const
{
    NiMatrix3 result;
    unsigned long ulClobber;

    asm __volatile__("
        MFC1            %0,      %2
        #  Load matrix 1
        LQC2            vf01,    0x00(%1)        # VF1 = mat1 col0
        LQC2            vf02,    0x10(%1)        # VF2 = mat1 col1
        LQC2            vf03,    0x20(%1)        # VF3 = mat1 col2
        #  We now have:
        #          W     Z     Y     X   
        #       -------------------------
        #  VF1  |  0  | A20 | A10 | A00 |
        #  VF2  |  0  | A21 | A11 | A01 |
        #  VF3  |  0  | A22 | A12 | A02 |
        #       -------------------------
        #  Load the scalar
        QMTC2           %0,     vf4             # Load the scalar into VF4x
        
        #  Do the multiply
        VMULx.xyz       vf01,    vf01,    vf04
        VMULx.xyz       vf02,    vf02,    vf04
        VMULx.xyz       vf03,    vf03,    vf04
        
        #          W       Z        Y        X      
        #       ----------------------------------
        #  VF1  |  0  | fS*A20 | fS*A10 | fS*A00 |
        #  VF2  |  0  | fS*A21 | fS*A11 | fS*A01 |
        #  VF3  |  0  | fS*A22 | fS*A12 | fS*A20 |
        #       ----------------------------------
        #  Store the result
        SQC2            vf01,    0x00(%3)
        SQC2            vf02,    0x10(%3)
        SQC2            vf03,    0x20(%3)
    ": "=&r" (ulClobber)
     : "r" (this), "f" (fScalar), "r" (&result)
    );

    return result;
}
//---------------------------------------------------------------------------
NiPoint3 NiMatrix3::operator* (const NiPoint3& pt) const
{
    NiPoint3    ptOut;

    asm __volatile__("
        #  Load matrix 1
        LQC2            vf4,    0x00(%0)        # VF4 = mat1 col0
        LQC2            vf5,    0x10(%0)        # VF5 = mat1 col1
        LQC2            vf6,    0x20(%0)        # VF6 = mat1 col2
        
        LDR             $8,     0x00(%1)
        LDL             $8,     0x07(%1)
        LW              $9,     0x08(%1)        # R10 = 0,0,0,v.z
        PCPYLD          $10,    $9,     $8      # R13 = 0,z,y,x
        QMTC2           $10,    vf8             # VF8 = Src Vector
        
        #  No transform in this case!!!!!!!!
        VMULAx.xyz      ACC,    vf4,    vf8     # ACCd  =        VF4d * VF8x
        VMADDAy.xyz     ACC,    vf5,    vf8     # ACCd  = ACCd + VF5d * VF8y
        VMADDz.xyz      vf12,   vf6,    vf8     # VF12d = ACCd + VF6d * VF8z
        QMFC2           $10,    vf12            # R10 = result
        
        SW              $10,    0x00(%2)        # Store result X
        PROT3W          $9,     $10             # Rotate y into lsw
        SW              $9,     0x04(%2)        # Store result y
        PROT3W          $10,    $9              # Rotate z into lsw
        SW              $10,    0x08(%2)        # Store result z
    ": 
     : "r"(this),"r"(&pt),"r"(&ptOut)
     : "$8", "$9", "$10"
    );

    return ptOut;
}
//---------------------------------------------------------------------------
NiPoint3 operator* (const NiPoint3& pt, const NiMatrix3& mat)
{
    NiPoint3 ptOut;
    
    asm __volatile__("
        #  Load matrix 1
        LQC2            vf1,    0x00(%0)        # VF1 = mat1 col0
        LQC2            vf2,    0x10(%0)        # VF2 = mat1 col1
        LQC2            vf3,    0x20(%0)        # VF3 = mat1 col2
        #          W     Z     Y     X   
        #       -------------------------
        #  VF1  |  0  | A20 | A10 | A00 |
        #  VF2  |  0  | A21 | A11 | A01 |
        #  VF3  |  0  | A22 | A12 | A02 |
        #       -------------------------
        VMOVE           vf4,    vf1             # VF4 =  0 |A20|A10|A00
        VMOVE           vf5,    vf2             # VF5 =  0 |A21|A11|A01
        VMOVE           vf6,    vf3             # VF6 =  0 |A22|A12|A02
        # Shift em
        VADDx.z         vf1,    vf0,    vf6     # VF1 =  0 |A02|A10|A00
        VADDx.y         vf1,    vf0,    vf5     # VF1 =  0 |A02|A01|A00
        VADDy.x         vf2,    vf0,    vf4     # VF2 =  0 |A21|A11|A10
        VADDy.z         vf2,    vf0,    vf6     # VF2 =  0 |A12|A11|A10
        VADDz.x         vf3,    vf0,    vf4     # VF3 =  0 |A22|A21|A20
        VADDz.y         vf3,    vf0,    vf5     # VF3 =  0 |A22|A21|A20
        #          W     Z     Y     X   
        #       -------------------------
        #  VF1  |  0  | A02 | A01 | A00 |
        #  VF2  |  0  | A12 | A11 | A10 |
        #  VF3  |  0  | A22 | A21 | A20 |
        #       -------------------------
        #   Load the point
        LDR             $8,     0x00(%1)
        LDL             $8,     0x07(%1)
        LW              $9,     0x08(%1)        # R9  = 0,0,0,v.z
        PCPYLD          $10,    $9,     $8      # R10 = 0,z,y,x
        QMTC2           $10,    vf8             # VF8 = Src Vector
        
        #  No transform in this case!!!!!!!!
        VMULAx.xyz      ACC,    vf1,    vf8     # ACCd  =      
        VMADDAy.xyz     ACC,    vf2,    vf8     # ACCd  = ACCd+
        VMADDz.xyz      vf12,   vf3,    vf8     # VF12d = ACCd+
        QMFC2           $10,    vf12            # R10 = result
        
        SW              $10,    0x00(%2)        # Store result X
        PROT3W          $9,     $10             # Rotate y into lsw
        SW              $9,     0x04(%2)        # Store result y
        PROT3W          $10,    $9              # Rotate z into lsw
        SW              $10,    0x08(%2)        # Store result z
    ": 
     : "r"(&mat),"r"(&pt),"r"(&ptOut)
     : "$8", "$9", "$10"
    );

    return ptOut;
}
//---------------------------------------------------------------------------
NiMatrix3 NiMatrix3::Inverse () const
{
    NiMatrix3 inv;
    
    if ( Inverse(inv) == false )
        inv.MakeZero( );

    return inv;
}
//---------------------------------------------------------------------------
bool NiMatrix3::Inverse (NiMatrix3& inv) const
{
    // Invert a 3x3 using cofactors.  This is about 8 times faster than
    // the Numerical Recipes code which uses Gaussian elimination.
    inv.m_pEntry[0].SetVector(
        m_pEntry[1].Y() * m_pEntry[2].Z() - 
        m_pEntry[2].Y() * m_pEntry[1].Z(),
        m_pEntry[2].Y() * m_pEntry[0].Z() - 
        m_pEntry[0].Y() * m_pEntry[2].Z(),
        m_pEntry[0].Y() * m_pEntry[1].Z() - 
        m_pEntry[1].Y() * m_pEntry[0].Z());

    inv.m_pEntry[1].SetVector(
        m_pEntry[2].X() * m_pEntry[1].Z() - 
        m_pEntry[1].X() * m_pEntry[2].Z(),
        m_pEntry[0].X() * m_pEntry[2].Z() - 
        m_pEntry[2].X() * m_pEntry[0].Z(),
        m_pEntry[1].X() * m_pEntry[0].Z() - 
        m_pEntry[0].X() * m_pEntry[1].Z());

    inv.m_pEntry[2].SetVector(
        m_pEntry[1].X() * m_pEntry[2].Y() - 
        m_pEntry[2].X() * m_pEntry[1].Y(),
        m_pEntry[2].X() * m_pEntry[0].Y() - 
        m_pEntry[0].X() * m_pEntry[2].Y(),
        m_pEntry[0].X() * m_pEntry[1].Y() - 
        m_pEntry[1].X() * m_pEntry[0].Y());

    float fDet = 
        m_pEntry[0].X() * inv.m_pEntry[0].X() +
        m_pEntry[1].X() * inv.m_pEntry[0].Y() +
        m_pEntry[2].X() * inv.m_pEntry[0].Z();
    if ( NiAbs(fDet) <= 1e-06f )
    {
        return false;
    }
    
    float fInvdet = 1.0f/fDet;

    for (int col = 0; col < 3; col++)
    {
        inv.m_pEntry[col] *= fInvdet;
    }

    return true;
}
//---------------------------------------------------------------------------
NiMatrix3 NiMatrix3::Transpose () const
{
    NiPoint3 row[3];

    GetRow( 0, row[0] );
    GetRow( 1, row[1] );
    GetRow( 2, row[2] );

    return NiMatrix3( row[0], row[1], row[2] );
}
//---------------------------------------------------------------------------
void NiMatrix3::ExtractAngleAndAxis (float& fAngle, float& fX, float& fY,
    float& fZ) const
{
    // Let (x,y,z) be the unit-length axis and let A be an angle of rotation.
    // The rotation matrix is R = I + sin(A)*P + (1-cos(A))*P^2 where
    // I is the identity and
    //
    //       +-        -+
    //   P = |  0 +z -y |
    //       | -z  0 +x |
    //       | +y -x  0 |
    //       +-        -+
    //
    // Some algebra will show that
    //
    //   cos(A) = (trace(R)-1)/2  and  R - R^t = 2*sin(A)*P

    float fTrace = m_pEntry[0].X() + m_pEntry[1].Y() + m_pEntry[2].Z();
    fAngle = NiACos(0.5f * (fTrace - 1.0f));

    fX = m_pEntry[2].Y() - m_pEntry[1].Z();
    fY = m_pEntry[0].Z() - m_pEntry[2].X();
    fZ = m_pEntry[1].X() - m_pEntry[0].Y();
    float fLength = NiSqrt(fX * fX + fY * fY + fZ * fZ);
    const float fEpsilon = 1e-06f;
    if ( fLength > fEpsilon )
    {
        float fInvLength = 1.0f/fLength;
        fX *= fInvLength;
        fY *= fInvLength;
        fZ *= fInvLength;
    }
    else  // angle is 0 or pi
    {
        if ( fAngle > 1.0f )  // any number strictly between 0 and pi works
        {
            // angle must be pi
            fX = NiSqrt(0.5f * (1.0f + m_pEntry[0].X()));
            fY = NiSqrt(0.5f * (1.0f + m_pEntry[1].Y()));
            fZ = NiSqrt(0.5f * (1.0f + m_pEntry[2].Z()));

            // determine signs of axis components
            float tx, ty, tz;
            tx = 
                m_pEntry[0].X()*fX + 
                m_pEntry[1].X()*fY + 
                m_pEntry[2].X()*fZ -fX;
            ty = 
                m_pEntry[0].Y()*fX + 
                m_pEntry[1].Y()*fY + 
                m_pEntry[2].Y()*fZ -fY;
            tz = 
                m_pEntry[0].Z()*fX + 
                m_pEntry[1].Z()*fY + 
                m_pEntry[2].Z()*fZ -fZ;
            fLength = tx*tx + ty*ty + tz*tz;
            if ( fLength < fEpsilon )
                return;

            fY = -fY;
            tx = 
                m_pEntry[0].X()*fX + 
                m_pEntry[0].Y()*fY + 
                m_pEntry[0].Z()*fZ -fX;
            ty = 
                m_pEntry[1].X()*fX + 
                m_pEntry[1].Y()*fY + 
                m_pEntry[1].Z()*fZ -fY;
            tz = 
                m_pEntry[2].X()*fX + 
                m_pEntry[2].Y()*fY + 
                m_pEntry[2].Z()*fZ -fZ;
            fLength = tx*tx + ty*ty + tz*tz;
            if ( fLength < fEpsilon )
                return;

            fZ = -fZ;
            tx = m_pEntry[0].X()*fX+m_pEntry[1].X()*fY+m_pEntry[2].X()*fZ-fX;
            ty = m_pEntry[0].Y()*fX+m_pEntry[1].Y()*fY+m_pEntry[2].Y()*fZ-fY;
            tz = m_pEntry[0].Z()*fX+m_pEntry[1].Z()*fY+m_pEntry[2].Z()*fZ-fZ;
            fLength = tx*tx + ty*ty + tz*tz;
            if ( fLength < fEpsilon )
                return;

            fY = -fY;
            tx = m_pEntry[0].X()*fX+m_pEntry[1].X()*fY+m_pEntry[2].X()*fZ-fX;
            ty = m_pEntry[0].Y()*fX+m_pEntry[1].Y()*fY+m_pEntry[2].Y()*fZ-fY;
            tz = m_pEntry[0].Z()*fX+m_pEntry[1].Z()*fY+m_pEntry[2].Z()*fZ-fZ;
            fLength = tx*tx + ty*ty + tz*tz;
            if ( fLength < fEpsilon )
                return;
        }
        else
        {
            // Angle is zero, matrix is the identity, no unique axis, so
            // return (1,0,0) for as good a guess as any.
            fX = 1.0f;
            fY = 0.0f;
            fZ = 0.0f;
        }
    }
}
//---------------------------------------------------------------------------
bool NiMatrix3::Reorthogonalize ()
{
    // Factor M = QR where Q is orthogonal and R is upper triangular.
    // Algorithm uses Gram-Schmidt orthogonalization (the QR algorithm).
    //
    // If M = [ m0 | m1 | m2 ] and Q = [ q0 | q1 | q2 ], then
    //
    //   q0 = m0/|m0|
    //   q1 = (m1-(q0*m1)q0)/|m1-(q0*m1)q0|
    //   q2 = (m2-(q0*m2)q0-(q1*m2)q1)/|m2-(q0*m2)q0-(q1*m2)q1|
    //
    // where |V| indicates length of vector V and A*B indicates dot
    // product of vectors A and B.  The matrix R has entries
    //
    //   r00 = q0*m0  r01 = q0*m1  r02 = q0*m2
    //   r10 = 0      r11 = q1*m1  r12 = q1*m2
    //   r20 = 0      r21 = 0      r22 = q2*m2
    //
    // The reorthogonalization replaces current matrix by computed Q.

    const float fEpsilon = 1e-05f;

    // unitize column 0
    float fLength = NiSqrt(m_pEntry[0].X() * m_pEntry[0].X() + 
        m_pEntry[0].Y() * m_pEntry[0].Y() + 
        m_pEntry[0].Z() * m_pEntry[0].Z());
    if ( fLength < fEpsilon )
        return false;
    float fInvLength = 1.0f/fLength;
    m_pEntry[0] *= fInvLength;

    // project out column 0 from column 1
    float fDot = m_pEntry[0].X() * m_pEntry[1].X() + 
        m_pEntry[0].Y() * m_pEntry[1].Y() + 
        m_pEntry[0].Z() * m_pEntry[1].Z();
    m_pEntry[1] -= m_pEntry[0] * fDot;

    // unitize column 1
    fLength = NiSqrt(m_pEntry[1].X() * m_pEntry[1].X() + 
        m_pEntry[1].Y() * m_pEntry[1].Y() + 
        m_pEntry[1].Z() * m_pEntry[1].Z());
    if ( fLength < fEpsilon )
        return false;
    fInvLength = 1.0f/fLength;
    m_pEntry[1] *= fInvLength;

    // project out column 0 from column 2
    fDot = 
        m_pEntry[0].X() * m_pEntry[2].X() + 
        m_pEntry[0].Y() * m_pEntry[2].Y() +
        m_pEntry[0].Z() * m_pEntry[2].Z();
    m_pEntry[2] -= m_pEntry[0] * fDot;

    // project out column 1 from column 2
    fDot = 
        m_pEntry[1].X() * m_pEntry[2].X() + 
        m_pEntry[1].Y() * m_pEntry[2].Y() +
        m_pEntry[1].Z() * m_pEntry[2].Z();
    m_pEntry[2] -= m_pEntry[1] * fDot;

    // unitize column 2
    fLength = NiSqrt(m_pEntry[2].X() * m_pEntry[2].X() +
        m_pEntry[2].Y() * m_pEntry[2].Y() + 
        m_pEntry[2].Z() * m_pEntry[2].Z());
    if ( fLength < fEpsilon )
        return false;
    fInvLength = 1.0f/fLength;
    m_pEntry[2] *= fInvLength;

    return true;
}
//---------------------------------------------------------------------------
NiMatrix3 NiMatrix3::TransposeTimes (const NiMatrix3& mat) const
{
    NiMatrix3 prd;

    prd = Transpose( );

    asm __volatile__("
        #  Load matrix A
        LQC2            vf1,    0x00(%0)        # VF1 = mat1 col0
        LQC2            vf2,    0x10(%0)        # VF2 = mat1 col1
        LQC2            vf3,    0x20(%0)        # VF3 = mat1 col2
        #  Load matrix B
        LQC2            vf4,    0x00(%1)        # VF7 = mat2 col0
        LQC2            vf5,    0x10(%1)        # VF8 = mat2 col1
        LQC2            vf6,    0x20(%1)        # VF9 = mat2 col2
        
        #  We now have:
        #               MATRIX A                         MATRIX B
        #          W     Z     Y     X              W     Z     Y     X      
        #       -------------------------        -------------------------  
        #  VF1  |  0  | A02 | A01 | A00 |   VF4  |  0  | B20 | B10 | B00 |   
        #  VF2  |  0  | A12 | A11 | A10 |   VF5  |  0  | B21 | B11 | B01 |   
        #  VF3  |  0  | A22 | A21 | A20 |   VF6  |  0  | B22 | B12 | B02 |   
        #       -------------------------        -------------------------  
        
        #  We want:
   #       W
   #     --------------------------------------------------------------------
   #   7 | 0 |A02B00+A12B10+A22B20|A01B00+A11B10+A21B20|A00B00+A10B10+A20B20|
   #     --------------------------------------------------------------------
   #   8 | 0 |A02B01+A12B11+A22B21|A01B01+A11B11+A21B21|A00B01+A10B11+A20B21|
   #     --------------------------------------------------------------------
   #   9 | 0 |A02B02+A12B12+A22B22|A01B02+A11B12+A21B22|A00B02+A10B12+A20B22|
   #     --------------------------------------------------------------------
        
        # Do the mult/add
        VMULAx.xyzw     ACC,    vf1,    vf4     # ACC  = A02B00,A01B00,A00B00
        VMADDAy.xyzw    ACC,    vf2,    vf4     # ACC += A12B10,A11B10,A10B10
        VMADDz.xyzw     vf7,    vf3,    vf4     # VF7 += A22B20,A21B20,A20B20
        
        VMULAx.xyzw     ACC,    vf1,    vf5     # ACC  = A02B01,A01B01,A00B01
        VMADDAy.xyzw    ACC,    vf2,    vf5     # ACC += A12B11,A11B11,A10B11
        VMADDz.xyzw     vf8,    vf3,    vf5     # VF8 += A22B21,A21B21,A20B21
        
        VMULAx.xyzw     ACC,    vf1,    vf6     # ACC  = A02B02,A01B02,A00B02
        VMADDAy.xyzw    ACC,    vf2,    vf6     # ACC += A12B12,A11B12,A10B12
        VMADDz.xyzw     vf9,    vf3,    vf6     # VF9 += A22B22,A21B22,A20B22
        
        #  Store the result
        SQC2            vf7,    0x00(%0)
        SQC2            vf8,    0x10(%0)
        SQC2            vf9,    0x20(%0)
    ": 
     : "r" (&prd), "r" (&mat)
    );

    return prd;
}
//---------------------------------------------------------------------------
NiMatrix3 NiMatrix3::Congruence (const NiMatrix3& rot) const
{
    NiMatrix3 prod;
    float fVal;

    int iRow, iCol, iMid;
    for (iRow = 0; iRow < 3; iRow++)
    {
        for (iCol = 0; iCol < 3; iCol++)
        {
            prod.SetEntry( iRow,iCol, 0.0f );
            for (iMid = 0; iMid < 3; iMid++)
            {
                fVal = prod.GetEntry( iRow,iCol );
                fVal += rot.GetEntry( iRow,iMid ) * GetEntry( iMid,iCol );
                prod.SetEntry( iRow,iCol, fVal );
            }
        }
    }

    NiMatrix3 cong;
    for (iRow = 0; iRow < 3; iRow++)
    {
        for (iCol = 0; iCol < 3; iCol++)
        {
            cong.SetEntry( iRow,iCol, 0.0f );
            for (iMid = 0; iMid < 3; iMid++)
            {
                fVal = cong.GetEntry( iRow,iCol );
                fVal += prod.GetEntry( iRow,iMid ) * 
                    rot.GetEntry( iCol,iMid );
                cong.SetEntry( iRow,iCol, fVal );
            }
        }
    }

    return cong;
}
//---------------------------------------------------------------------------
void NiMatrix3::TransformVertices (const NiMatrix3& rot, const NiPoint3& trn,
    unsigned int uiVertexCount, const NiPoint3* pInVertex,
    NiPoint3* pOutVertex)
{
    asm __volatile__("
        VSUB.xyzw       vf8,    vf0,    vf0
        #  Load the matrix
        LQC2            vf4,    0x00(%0)        # VF4 = mat1 col0
        LQC2            vf5,    0x10(%0)        # VF5 = mat1 col1
        LQC2            vf6,    0x20(%0)        # VF6 = mat1 col2
        #  Load the translation
        LDR             $8,     0x00(%1)        # R8  = ?,?,?,x
        LDL             $8,     0x07(%1)        # R8  = ?,?,y,x
        LWU             $9,     0x08(%1)        # R9  = 0,0,0,z
        LI              $10,    1               # R10 = 0,0,0,1
        PEXTLW          $11,    $10,    $9      # R11 = 0,S,1,z
        PCPYLD          $12,    $11,    $8      # R12 = 1,z,y,x
        QMTC2           $12,    vf7             # VF8 = Src Vector
    _NiMat3_TxVertsLoop:
        # Load the vertex
        LDR             $8,     0x00(%3)        # R8  = ?,?,?,x
        LDL             $8,     0x07(%3)        # R8  = ?,?,y,x
        LWU             $9,     0x08(%3)        # R9  = 0,0,0,z
        PCPYLD          $10,    $9,     $8      # R10 = 0,z,y,x
        QMTC2           $10,    vf8             # VF8 = Src Vector
        VMULAx.xyz      ACC,    vf4,    vf8     # ACCd  =      VF4d*VF8x
        VMADDAy.xyz     ACC,    vf5,    vf8     # ACCd  = ACCd+VF5d*VF8y
        VMADDAz.xyz     ACC,    vf6,    vf8     # ACCd  = ACCd+VF6d*VF8z
        VMADDw.xyz      vf12,   vf7,    vf00    # VF12d = ACCd+VF7d*1
        QMFC2           $10,    vf12            # R10 = result
        SW              $10,    0x00(%4)        # Store result X
        PROT3W          $11,    $10             # Rotate y into lsw
        SW              $11,    0x04(%4)        # Store result y
        PROT3W          $10,    $11             # Rotate z into lsw
        SW              $10,    0x08(%4)        # Store result z
        ADDI            %2,     -1              # Decrement the counter
        ADDI            %3,     0x0C            # Increment the src vector
        ADDI            %4,     0x0C            # Increment the dst vector
        BNE             $0,     %2,     _NiMat3_TxVertsLoop # b if ctr != 0
    ": 
     : "r"(&rot),"r"(&trn),"r"(uiVertexCount),"r"(pInVertex),"r"(pOutVertex) 
     : "$8", "$9", "$10", "$11", "$12"
    );
}
//---------------------------------------------------------------------------
void NiMatrix3::TransformNormals (const NiMatrix3& rot, 
    unsigned int uiNormalCount, const NiPoint3* pInNormal,
    NiPoint3* pOutNormal)
{
    NiMatrix3 kT = rot.Transpose();
    
    asm __volatile__(" 
        VSUB.xyzw       vf8,    vf0,    vf0
        #  Load the matrix
        LQC2            vf4,    0x00(%0)        # VF4 = mat1 col0
        LQC2            vf5,    0x10(%0)        # VF5 = mat1 col1
        LQC2            vf6,    0x20(%0)        # VF6 = mat1 col2
    _NiMat3_TxNormsLoop:
        # Load the vertex
        LDR             $8,     0x00(%2)        # R8  = ?,?,?,x
        LDL             $8,     0x07(%2)        # R8  = ?,?,y,x
        LWU             $9,     0x08(%2)        # R10 = 0,0,0,z
        PCPYLD          $10,    $9,     $8      # R10 = 0,z,y,x
        QMTC2           $10,    vf8             # VF8 = Src Vector
        VMULAx.xyz      ACC,    vf4,    vf8     # ACCd  =        VF4d * VF8x
        VMADDAy.xyz     ACC,    vf5,    vf8     # ACCd  = ACCd + VF5d * VF8y
        VMADDz.xyz      vf12,   vf6,    vf8     # VF12d = ACCd + VF6d * VF8z
        QMFC2           $10,    vf12            # R10 = result
        SW              $10,    0x00(%3)        # Store result X
        PROT3W          $11,    $10             # Rotate y into lsw
        SW              $11,    0x04(%3)        # Store result y
        PROT3W          $10,    $11             # Rotate z into lsw
        SW              $10,    0x08(%3)        # Store result z
        ADDI            %1,     -1              # Decrement the counter
        ADDI            %2,     0x0C            # Increment the src vector
        ADDI            %3,     0x0C            # Increment the dst vector
        BNE             $0,     %1,     _NiMat3_TxNormsLoop   # b if ctr != 0
    ": 
     : "r"(&kT),"r"(uiNormalCount),"r"(pInNormal),"r"(pOutNormal) 
     : "$8", "$9", "$10", "$11"
    );
}
//---------------------------------------------------------------------------
void NiMatrix3::TransformVerticesAndNormals (const NiMatrix3& rot,
    const NiPoint3& trn, unsigned int uiCount, const NiPoint3* pInVertex,
    NiPoint3* pOutVertex, const NiPoint3* pInNormal,
    NiPoint3* pOutNormal)
{
    asm __volatile__(" 
        VSUB.xyzw       vf8,    vf0,    vf0
        #  Load the matrix
        LQC2            vf4,    0x00(%0)        # VF4 = mat1 col0
        LQC2            vf5,    0x10(%0)        # VF5 = mat1 col1
        LQC2            vf6,    0x20(%0)        # VF6 = mat1 col2
        
        #  Load the translation
        LDR             $8,     0x00(%1)        # R8  = ?,?,?,x
        LDL             $8,     0x07(%1)        # R8  = ?,?,y,x
        LWU             $9,     0x08(%1)        # R9  = 0,0,0,v.z
        LI              $10,    1               # R10 = 0,0,0,1
        PEXTLW          $11,    $10,    $9      # R11 = 0,S,1,z
        PCPYLD          $12,    $11,    $8      # R12 = 0,z,y,x
        QMTC2           $12,    vf7             # VF7 = Src Vector
    _NiMat3_TxVAndNLoop:
        # Transform the vertex
        LDR             $8,     0x00(%3)        # Load the vertex
        LDL             $8,     0x07(%3)
        LWU             $9,     0x08(%3)        # R9  = 0,0,0,z
        PCPYLD          $10,    $9,     $8      # R10 = 0,z,y,x
        QMTC2           $10,    vf8             # VF8 = Src Vector
        VMULAx.xyz      ACC,    vf4,    vf8     # ACCd  =        VF4d * VF8x
        VMADDAy.xyz     ACC,    vf5,    vf8     # ACCd  = ACCd + VF5d * VF8y
        VMADDAz.xyz     ACC,    vf6,    vf8     # ACCd  = ACCd + VF6d * VF8z
        VMADDw.xyz      vf12,   vf7,    vf00    # VF12d = ACCd + VF7d * VF8w
        QMFC2           $10,    vf12            # R10 = result
        SW              $10,    0x00(%4)        # Store result X
        PROT3W          $11,    $10             # Rotate y into lsw
        SW              $11,    0x04(%4)        # Store result y
        PROT3W          $10,    $11             # Rotate z into lsw
        SW              $10,    0x08(%4)        # Store result z
        # Transform the normal
        LDR             $8,     0x00(%5)        # Load the normal
        LDL             $8,     0x07(%5)
        LWU             $9,     0x08(%5)        # R10 = 0,0,0,v.z
        PCPYLD          $10,    $9,     $8      # R13 = 0,z,y,x
        QMTC2           $10,    vf8             # VF8 = Src Normal
        VMULAx.xyz      ACC,    vf4,    vf8     # ACCd  =        VF4d * VF8x
        VMADDAy.xyz     ACC,    vf5,    vf8     # ACCd  = ACCd + VF5d * VF8y
        VMADDz.xyz      vf12,   vf6,    vf8     # VF12d = ACCd + VF6d * VF7z
        QMFC2           $10,    vf12            # R10 = result
        SW              $10,    0x00(%6)        # Store result X
        PROT3W          $11,    $10             # Rotate y into lsw
        SW              $11,    0x04(%6)        # Store result y
        PROT3W          $10,    $11             # Rotate z into lsw
        SW              $10,    0x08(%6)        # Store result z
        # Next
        ADDI            %2,     -1              # Decrement the counter
        ADDI            %3,     0x0C            # Increment the src vector
        ADDI            %4,     0x0C            # Increment the dst vector
        ADDI            %5,     0x0C            # Increment the src normal
        ADDI            %6,     0x0C            # Increment the dst normal
        BNE             $0,     %2,       _NiMat3_TxVAndNLoop   # b if ctr != 0
    ": 
     : "r"(&rot),"r"(&trn),"r"(uiCount),"r"(pInVertex),"r"(pOutVertex),
       "r"(pInNormal),"r"(pOutNormal) 
     : "$8", "$9", "$10", "$11", "$12"
    );
}
//---------------------------------------------------------------------------
void NiMatrix3::EigenSolveSymmetric (float afEigenvalue[3],
    NiPoint3 akEigenvector[3])
{
    NiMatrix3 kMat = *this;
    float afSubd[2];
    bool bReflection = kMat.Tridiagonal(afEigenvalue, afSubd);
    bool bConverged = kMat.QLAlgorithm(afEigenvalue, afSubd);
    assert(bConverged);

    // The columns of the matrix are the eigenvectors.  The tridiagonal
    // algorithm produces a reflection matrix, and the QL algorithm
    // postmultiplies by rotations.  The end result is a reflection matrix.
    // The last column has its signs changed to produce a rotation matrix,
    // therefore allowing an application to use the columns for a right-hand
    // coordinate system.
    akEigenvector[0].x = kMat.m_pEntry[0].X();
    akEigenvector[0].y = kMat.m_pEntry[0].Y();
    akEigenvector[0].z = kMat.m_pEntry[0].Z();
    akEigenvector[1].x = kMat.m_pEntry[1].X();
    akEigenvector[1].y = kMat.m_pEntry[1].Y();
    akEigenvector[1].z = kMat.m_pEntry[1].Z();
    if (bReflection)
    {
        akEigenvector[2].x = -kMat.m_pEntry[2].X();
        akEigenvector[2].y = -kMat.m_pEntry[2].Y();
        akEigenvector[2].z = -kMat.m_pEntry[2].Z();
    }
    else
    {
        akEigenvector[2].x = kMat.m_pEntry[2].X();
        akEigenvector[2].y = kMat.m_pEntry[2].Y();
        akEigenvector[2].z = kMat.m_pEntry[2].Z();
    }
}
//----------------------------------------------------------------------------
bool NiMatrix3::Tridiagonal (float afDiag[3], float afSubd[2])
{
    // Householder reduction T = Q^t M Q
    //   Input:   
    //     mat, symmetric 3x3 matrix M
    //   Output:  
    //     mat, orthogonal matrix Q
    //     diag, diagonal entries of T
    //     subd, subdiagonal entries of T (T is symmetric)

    float fM00 = m_pEntry[0].X();
    float fM01 = m_pEntry[1].X();
    float fM02 = m_pEntry[2].X();
    float fM11 = m_pEntry[1].Y();
    float fM12 = m_pEntry[2].Y();
    float fM22 = m_pEntry[2].Z();

    afDiag[0] = fM00;

    const float fEpsilon = 1e-08f;
    if (NiAbs(fM02) >= fEpsilon)
    {
        afSubd[0] = NiSqrt(fM01 * fM01 + fM02 * fM02);
        float fInvLength = 1.0f / afSubd[0];
        fM01 *= fInvLength;
        fM02 *= fInvLength;
        float fTmp = 2.0f * fM01 * fM12 + fM02 * (fM22 - fM11);
        afDiag[1] = fM11 + fM02 * fTmp;
        afDiag[2] = fM22 - fM02 * fTmp;
        afSubd[1] = fM12 - fM01 * fTmp;
        m_pEntry[0].SetVector(1.0f, 0.0f, 0.0f);
        m_pEntry[1].SetVector(0.0f, fM01, fM02);
        m_pEntry[2].SetVector(0.0f, fM02, -fM01);
        return true;
    }
    else
    {
        afDiag[1] = fM11;
        afDiag[2] = fM22;
        afSubd[0] = fM01;
        afSubd[1] = fM12;
        MakeIdentity();
        return false;
    }
}
//---------------------------------------------------------------------------
bool NiMatrix3::QLAlgorithm (float afDiag[3], float afSubd[2])
{
    const int iMax = 32;
    for (int i = 0; i < iMax; i++)
    {
        float fSum, fDiff, fDiscr, fEValue0, fEValue1, fCos, fSin, fTmp;

        fSum = NiAbs(afDiag[0]) + NiAbs(afDiag[1]);
        if (NiAbs(afSubd[0]) + fSum == fSum)
        {
            // The matrix is effectively
            //       +-        -+
            //   M = | d0  0  0 |
            //       | 0  d1 s1 |
            //       | 0  s1 d2 |
            //       +-        -+

            afSubd[0] = 0.0f;

            // Test if the matrix is already diagonal.
            fSum = NiAbs(afDiag[1]) + NiAbs(afDiag[2]);
            if (NiAbs(afSubd[1]) + fSum == fSum)
            {
                // The current orthogonal matrix and the diagonal array do
                // not need to be updated. 
                afSubd[1] = 0.0f;
                return true;
            }

            // Compute the eigenvalues as roots of a quadratic equation.
            fSum = afDiag[1] + afDiag[2];
            fDiff = afDiag[1] - afDiag[2];
            fDiscr = NiSqrt(fDiff * fDiff + 4.0f * afSubd[1] * afSubd[1]);
            fEValue0 = 0.5f * (fSum - fDiscr);
            fEValue1 = 0.5f * (fSum + fDiscr);

            // Compute the Givens rotation.
            if (fDiff >= 0.0f)
            {
                fCos = afSubd[1];
                fSin = afDiag[1] - fEValue0;
            }
            else
            {
                fCos = afDiag[2] - fEValue0;
                fSin = afSubd[1];
            }
            fTmp = 1.0f / NiSqrt(fCos * fCos + fSin * fSin);
            fCos *= fTmp;
            fSin *= fTmp;

            // Postmultiply the current orthogonal matrix with the Givens
            // rotation.
            fTmp = m_pEntry[2].X();
            m_pEntry[2].SetX(fSin * m_pEntry[1].X() + fCos * fTmp);
            m_pEntry[1].SetX(fCos * m_pEntry[1].X() - fSin * fTmp);
            fTmp = m_pEntry[2].Y();
            m_pEntry[2].SetY(fSin * m_pEntry[1].Y() + fCos * fTmp);
            m_pEntry[1].SetY(fCos * m_pEntry[1].Y() - fSin * fTmp);
            fTmp = m_pEntry[2].Z();
            m_pEntry[2].SetZ(fSin * m_pEntry[1].Z() + fCos * fTmp);
            m_pEntry[1].SetZ(fCos * m_pEntry[1].Z() - fSin * fTmp);

            // Update the tridiagonal matrix.
            afDiag[1] = fEValue0;
            afDiag[2] = fEValue1;
            afSubd[1] = 0.0f;
            return true;
        }

        fSum = NiAbs(afDiag[1]) + NiAbs(afDiag[2]);
        if (NiAbs(afSubd[1]) + fSum == fSum)
        {
            // The matrix is effectively
            //       +-         -+
            //   M = | d0  s0  0 |
            //       | s0  d1  0 |
            //       | 0   0  d2 |
            //       +-         -+

            afSubd[1] = 0.0f;

            // Test if the matrix is already diagonal.
            fSum = NiAbs(afDiag[0]) + NiAbs(afDiag[1]);
            if (NiAbs(afSubd[0]) + fSum == fSum)
            {
                // The current orthogonal matrix and the diagonal array do
                // not need to be updated. 
                afSubd[0] = 0.0f;
                return true;
            }

            // Compute the eigenvalues as roots of a quadratic equation.
            fSum = afDiag[0] + afDiag[1];
            fDiff = afDiag[0] - afDiag[1];
            fDiscr = NiSqrt(fDiff * fDiff + 4.0f * afSubd[0] * afSubd[0]);
            fEValue0 = 0.5f * (fSum - fDiscr);
            fEValue1 = 0.5f * (fSum + fDiscr);

            // Compute the Givens rotation.
            if (fDiff >= 0.0f)
            {
                fCos = afSubd[0];
                fSin = afDiag[0] - fEValue0;
            }
            else
            {
                fCos = afDiag[1] - fEValue0;
                fSin = afSubd[0];
            }
            fTmp = 1.0f / NiSqrt(fCos * fCos + fSin * fSin);
            fCos *= fTmp;
            fSin *= fTmp;

            // Postmultiply the current orthogonal matrix with the Givens
            // rotation.
            fTmp = m_pEntry[1].X();
            m_pEntry[1].SetX(fSin * m_pEntry[0].X() + fCos * fTmp);
            m_pEntry[0].SetX(fCos * m_pEntry[0].X() - fSin * fTmp);
            fTmp = m_pEntry[1].Y();
            m_pEntry[1].SetY(fSin * m_pEntry[0].Y() + fCos * fTmp);
            m_pEntry[0].SetY(fCos * m_pEntry[0].Y() - fSin * fTmp);
            fTmp = m_pEntry[1].Z();
            m_pEntry[1].SetZ(fSin * m_pEntry[0].Z() + fCos * fTmp);
            m_pEntry[0].SetZ(fCos * m_pEntry[0].Z() - fSin * fTmp);

            // Update the tridiagonal matrix.
            afDiag[0] = fEValue0;
            afDiag[1] = fEValue1;
            afSubd[0] = 0.0f;
            return true;
        }

        // The matrix is
        //       +-        -+
        //   M = | d0 s0  0 |
        //       | s0 d1 s1 |
        //       | 0  s1 d2 |
        //       +-        -+

        // Set up the parameters for the first pass of the QL step.  The
        // value for A is the difference between diagonal term D[2] and the
        // implicit shift suggested by Wilkinson.
        float fRatio = (afDiag[1] - afDiag[0]) / (2.0f * afSubd[0]);
        float fRoot = NiSqrt(1.0f + fRatio * fRatio);
        float fB = afSubd[1];
        float fA = afDiag[2] - afDiag[0];
        if (fRatio >= 0.0f)
            fA += afSubd[0] / (fRatio + fRoot);
        else
            fA += afSubd[0] / (fRatio - fRoot);

        // Compute the Givens rotation for the first pass.
        if (NiAbs(fB) >= NiAbs(fA))
        {
            fRatio = fA / fB;
            fSin = 1.0f / NiSqrt(1.0f + fRatio * fRatio);
            fCos = fRatio * fSin;
        }
        else
        {
            fRatio = fB / fA;
            fCos = 1.0f / NiSqrt(1.0f + fRatio * fRatio);
            fSin = fRatio * fCos;
        }

        // Postmultiply the current orthogonal matrix with the Givens
        // rotation.
        fTmp = m_pEntry[2].X();
        m_pEntry[2].SetX(fSin * m_pEntry[1].X() + fCos * fTmp);
        m_pEntry[1].SetX(fCos * m_pEntry[1].X() - fSin * fTmp);
        fTmp = m_pEntry[2].Y();
        m_pEntry[2].SetY(fSin * m_pEntry[1].Y() + fCos * fTmp);
        m_pEntry[1].SetY(fCos * m_pEntry[1].Y() - fSin * fTmp);
        fTmp = m_pEntry[2].Z();
        m_pEntry[2].SetZ(fSin * m_pEntry[1].Z() + fCos * fTmp);
        m_pEntry[1].SetZ(fCos * m_pEntry[1].Z() - fSin * fTmp);

        // Set up the parameters for the second pass of the QL step.  The
        // values tmp0 and tmp1 are required to fully update the tridiagonal
        // matrix at the end of the second pass.
        float fTmp0 = (afDiag[1] - afDiag[2]) * fSin +
            2.0f * afSubd[1] * fCos;
        float fTmp1 = fCos * afSubd[0];
        fB = fSin * afSubd[0];
        fA = fCos * fTmp0 - afSubd[1];
        fTmp0 *= fSin;

        // Compute the Givens rotation for the second pass.  The subdiagonal
        // term S[1] in the tridiagonal matrix is updated at this time.
        if (NiAbs(fB) >= NiAbs(fA))
        {
            fRatio = fA / fB;
            fRoot = NiSqrt(1.0f + fRatio * fRatio);
            afSubd[1] = fB * fRoot;
            fSin = 1.0f / fRoot;
            fCos = fRatio * fSin;
        }
        else
        {
            fRatio = fB / fA;
            fRoot = NiSqrt(1.0f + fRatio * fRatio);
            afSubd[1] = fA * fRoot;
            fCos = 1.0f / fRoot;
            fSin = fRatio * fCos;
        }

        // Postmultiply the current orthogonal matrix with the Givens
        // rotation.
        fTmp = m_pEntry[1].X();
        m_pEntry[1].SetX(fSin * m_pEntry[0].X() + fCos * fTmp);
        m_pEntry[0].SetX(fCos * m_pEntry[0].X() - fSin * fTmp);
        fTmp = m_pEntry[1].Y();
        m_pEntry[1].SetY(fSin * m_pEntry[0].Y() + fCos * fTmp);
        m_pEntry[0].SetY(fCos * m_pEntry[0].Y() - fSin * fTmp);
        fTmp = m_pEntry[1].Z();
        m_pEntry[1].SetZ(fSin * m_pEntry[0].Z() + fCos * fTmp);
        m_pEntry[0].SetZ(fCos * m_pEntry[0].Z() - fSin * fTmp);

        // Complete the update of the tridiagonal matrix.
        float fTmp2 = afDiag[1] - fTmp0;
        afDiag[2] += fTmp0;
        fTmp0 = (afDiag[0] - fTmp2) * fSin + 2.0f * fTmp1 * fCos;
        afSubd[0] = fCos * fTmp0 - fTmp1;
        fTmp0 *= fSin;
        afDiag[1] = fTmp2 + fTmp0;
        afDiag[0] -= fTmp0;
    }
    return false;
}
//---------------------------------------------------------------------------
bool NiMatrix3::ToEulerAnglesXYZ (float& rfXAngle, float& rfYAngle,
    float& rfZAngle) const
{
    rfYAngle = -NiASin(m_pEntry[2].X());
    if ( rfYAngle < NI_HALF_PI )
    {
        if ( rfYAngle > -NI_HALF_PI )
        {
            rfXAngle = -NiFastATan2(-m_pEntry[2].Y(),m_pEntry[2].Z());
            rfZAngle = -NiFastATan2(-m_pEntry[1].X(),m_pEntry[0].X());
            return true;
        }
        else
        {
            // WARNING.  Not a unique solution.
            float fRmY = NiFastATan2(m_pEntry[0].Y(),m_pEntry[1].Y());
            rfZAngle = 0.0f;  // any angle works
            rfXAngle = fRmY - rfZAngle;
            return false;
        }
    }
    else
    {
        // WARNING.  Not a unique solution.
        float fRpY = NiFastATan2(m_pEntry[0].Y(),m_pEntry[1].Y());
        rfZAngle = 0.0f;  // any angle works
        rfXAngle = rfZAngle - fRpY;
        return false;
    }
}
//----------------------------------------------------------------------------
bool NiMatrix3::ToEulerAnglesXZY (float& rfXAngle, float& rfZAngle,
    float& rfYAngle) const
{
    rfZAngle = NiASin(m_pEntry[1].X());
    if ( rfZAngle < NI_HALF_PI )
    {
        if ( rfZAngle > -NI_HALF_PI )
        {
            rfXAngle = -NiFastATan2(m_pEntry[1].Z(),m_pEntry[1].Y());
            rfYAngle = -NiFastATan2(m_pEntry[2].X(),m_pEntry[0].X());
            return true;
        }
        else
        {
            // WARNING.  Not a unique solution.
            float fRmY = NiFastATan2(-m_pEntry[0].Z(),m_pEntry[2].Z());
            rfYAngle = 0.0f;  // any angle works
            rfXAngle = fRmY - rfYAngle;
            return false;
        }
    }
    else
    {
        // WARNING.  Not a unique solution.
        float fRpY = NiFastATan2(-m_pEntry[0].Z(),m_pEntry[2].Z());
        rfYAngle = 0.0f;  // any angle works
        rfXAngle = rfYAngle - fRpY;
        return false;
    }
}
//----------------------------------------------------------------------------
bool NiMatrix3::ToEulerAnglesYXZ (float& rfYAngle, float& rfXAngle,
    float& rfZAngle) const
{
    rfXAngle = NiASin(m_pEntry[2].Y());
    if ( rfXAngle < NI_HALF_PI )
    {
        if ( rfXAngle > -NI_HALF_PI )
        {
            rfYAngle = -NiFastATan2(m_pEntry[2].X(),m_pEntry[2].Z());
            rfZAngle = -NiFastATan2(m_pEntry[0].Y(),m_pEntry[1].Y());
            return true;
        }
        else
        {
            // WARNING.  Not a unique solution.
            float fRmY = NiFastATan2(-m_pEntry[1].X(),m_pEntry[0].X());
            rfZAngle = 0.0f;  // any angle works
            rfYAngle = fRmY - rfZAngle;
            return false;
        }
    }
    else
    {
        // WARNING.  Not a unique solution.
        float fRpY = NiFastATan2(-m_pEntry[1].X(),m_pEntry[0].X());
        rfZAngle = 0.0f;  // any angle works
        rfYAngle = rfZAngle - fRpY;
        return false;
    }
}
//----------------------------------------------------------------------------
bool NiMatrix3::ToEulerAnglesYZX (float& rfYAngle, float& rfZAngle,
    float& rfXAngle) const
{
    rfZAngle = -NiASin(m_pEntry[0].Y());
    if ( rfZAngle < NI_HALF_PI )
    {
        if ( rfZAngle > -NI_HALF_PI )
        {
            rfYAngle = -NiFastATan2(-m_pEntry[0].Z(),m_pEntry[0].X());
            rfXAngle = -NiFastATan2(-m_pEntry[2].Y(),m_pEntry[1].Y());
            return true;
        }
        else
        {
            // WARNING.  Not a unique solution.
            float fRmY = NiFastATan2(m_pEntry[1].Z(),m_pEntry[2].Z());
            rfXAngle = 0.0f;  // any angle works
            rfYAngle = fRmY - rfXAngle;
            return false;
        }
    }
    else
    {
        // WARNING.  Not a unique solution.
        float fRpY = NiFastATan2(m_pEntry[1].Z(),m_pEntry[2].Z());
        rfXAngle = 0.0f;  // any angle works
        rfYAngle = rfXAngle - fRpY;
        return false;
    }
}
//----------------------------------------------------------------------------
bool NiMatrix3::ToEulerAnglesZXY (float& rfZAngle, float& rfXAngle,
    float& rfYAngle) const
{
    rfXAngle = -NiASin(m_pEntry[1].Z());
    if ( rfXAngle < NI_HALF_PI )
    {
        if ( rfXAngle > -NI_HALF_PI )
        {
            rfZAngle = -NiFastATan2(-m_pEntry[1].X(),m_pEntry[1].Y());
            rfYAngle = -NiFastATan2(-m_pEntry[0].Z(),m_pEntry[2].Z());
            return true;
        }
        else
        {
            // WARNING.  Not a unique solution.
            float fRmY = NiFastATan2(m_pEntry[2].X(),m_pEntry[0].X());
            rfYAngle = 0.0f;  // any angle works
            rfZAngle = fRmY - rfYAngle;
            return false;
        }
    }
    else
    {
        // WARNING.  Not a unique solution.
        float fRpY = NiFastATan2(m_pEntry[2].X(),m_pEntry[0].X());
        rfYAngle = 0.0f;  // any angle works
        rfZAngle = rfYAngle - fRpY;
        return false;
    }
}
//----------------------------------------------------------------------------
bool NiMatrix3::ToEulerAnglesZYX (float& rfZAngle, float& rfYAngle,
    float& rfXAngle) const
{
    rfYAngle = NiASin(m_pEntry[0].Z());
    if ( rfYAngle < NI_HALF_PI )
    {
        if ( rfYAngle > -NI_HALF_PI )
        {
            rfZAngle = -NiFastATan2(m_pEntry[0].Y(),m_pEntry[0].X());
            rfXAngle = -NiFastATan2(m_pEntry[1].Z(),m_pEntry[2].Z());
            return true;
        }
        else
        {
            // WARNING.  Not a unique solution.
            float fRmY = NiFastATan2(-m_pEntry[1].X(),m_pEntry[2].X());
            rfXAngle = 0.0f;  // any angle works
            rfZAngle = fRmY - rfXAngle;
            return false;
        }
    }
    else
    {
        // WARNING.  Not a unique solution.
        float fRpY = NiFastATan2(-m_pEntry[1].X(),m_pEntry[2].X());
        rfXAngle = 0.0f;  // any angle works
        rfZAngle = rfXAngle - fRpY;
        return false;
    }
}
//----------------------------------------------------------------------------
void NiMatrix3::FromEulerAnglesXYZ (float fXAngle, float fYAngle,
    float fZAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kXRot*(kYRot*kZRot);
}
//----------------------------------------------------------------------------
void NiMatrix3::FromEulerAnglesXZY (float fXAngle, float fZAngle,
    float fYAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kXRot*(kZRot*kYRot);
}
//----------------------------------------------------------------------------
void NiMatrix3::FromEulerAnglesYXZ (float fYAngle, float fXAngle,
    float fZAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kYRot*(kXRot*kZRot);
}
//----------------------------------------------------------------------------
void NiMatrix3::FromEulerAnglesYZX (float fYAngle, float fZAngle,
    float fXAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kYRot*(kZRot*kXRot);
}
//----------------------------------------------------------------------------
void NiMatrix3::FromEulerAnglesZXY (float fZAngle, float fXAngle,
    float fYAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kZRot*(kXRot*kYRot);
}
//----------------------------------------------------------------------------
void NiMatrix3::FromEulerAnglesZYX (float fZAngle, float fYAngle,
    float fXAngle)
{
    NiMatrix3 kXRot, kYRot, kZRot;
    kXRot.MakeXRotation(fXAngle);
    kYRot.MakeYRotation(fYAngle);
    kZRot.MakeZRotation(fZAngle);
    *this = kZRot*(kYRot*kXRot);
}
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
void NiMatrix3::LoadBinary (NiStream& stream)
{
    float p[9];

    for (int i = 0; i < 9; i++)
    {
        NiStreamLoadBinary(stream, p[i]);
    }

    m_pEntry[0].SetVector(p[0], p[3], p[6]);
    m_pEntry[1].SetVector(p[1], p[4], p[7]);
    m_pEntry[2].SetVector(p[2], p[5], p[8]);
}
//---------------------------------------------------------------------------
void NiMatrix3::SaveBinary (NiStream& stream)
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            NiStreamSaveBinary(stream,GetEntry( row,col ));
        }
    }
}
//---------------------------------------------------------------------------
char* NiMatrix3::GetViewerString (const char* pPrefix) const
{
    char* pString = new char[strlen(pPrefix)+128];
    sprintf(pString,"%s = ((%f,%f,%f),(%f,%f,%f),(%f,%f,%f))",pPrefix,
        m_pEntry[0].X(),m_pEntry[1].X(),m_pEntry[2].X(),
        m_pEntry[0].Y(),m_pEntry[1].Y(),m_pEntry[2].Y(),
        m_pEntry[0].Z(),m_pEntry[1].Z(),m_pEntry[2].Z());
    return pString;
}
//---------------------------------------------------------------------------

#endif // !defined(_WIN32)