
	int16_T sec_a=0,sec_b=0,sec_c=0;
    int32_T Alpsat = 0, secsat = 0;
	int16_T ta = 0,tb = 0,tc = 0;
    int16_T tsec = 0;

    sec_a = Beta;										//Beta;
    Alpsat = ((Alp*(int32_T)28377)>>15);
    if(Alpsat>32767)
    {
        Alpsat = 32767;
    }
    else if(Alpsat<-32768)
    {
        Alpsat = -32768;
    }
    secsat = (-Beta>>1)+(Alpsat);			//(-0.5*Beta+(0.8660254*alpha));
    if(secsat>32767)
    {
        sec_b = 32767;
    }
    else if(secsat<-32768)
    {
        sec_b = -32768;
    }
    else
    {
         sec_b = secsat;
    }
    secsat = (-Beta>>1)-(Alpsat);			//(-0.5*Beta-(0.8660254*alpha));
    if(secsat>32767)
    {
        sec_c = 32767;
    }
    else if(secsat<-32768)
    {
        sec_c = -32768;
    }
    else
    {
         sec_c = secsat;
    }
    
    if(sec_a>=0.0f)
    {
        if(sec_b>=0.0f)                                            //	sector 1
       	{
    		tc = (32767 - (sec_a+sec_b))>>1;							//	t_1 = sec_b, t_2 =sec_a
            tb = sec_a+(tc);
            secsat = (int32_T)sec_b+(tb);
            if(secsat>32767)
            {
                ta = 32767;
            }
            else if(secsat<-32768)
            {
                ta = -32768;
            }
            else
            {
                ta = secsat;
            }
            tsec = 1;
        }
       else
        {   
            if(sec_c>=0.0f)												//	sector 3
        	{	
                ta = (32767 - (sec_a+sec_c))>>1;						//	t_1 = sec_a, t_2 =sec_c
        		tc = sec_c+(ta);
                secsat = (int32_T)sec_a+(tc);
                if(secsat>32767)
                {
                    tb = 32767;
                }
                else if(secsat<-32768)
                {
                    tb = -32768;
                }
                else
                {
                    tb = secsat;
                }
                tsec = 3;
            }
            else												//	sector 2
        	{	
                tc = (32767 + (sec_c+sec_b))>>1;					//	t_1 = -sec_c, t_2 =-sec_b
        		ta = -sec_c+(tc);
        		secsat = -(int32_T)(sec_b)+(ta);
                if(secsat>32767)
                {
                    tb = 32767;
                }
                else if(secsat<-32768)
                {
                    tb = -32768;
                }
                else
                {
                    tb = secsat;
                }
                tsec = 2;
            }
        }
    }
    else
    {
       if(sec_b>=0.0f)
        {
            if(sec_c>=0.0f)                                                 //sector 5
        	{	
                tb = (32767 - (sec_c+sec_b))>>1; 				//	t_1 = sec_c, t_2 =sec_b
        		ta = sec_b+(tb);
        		secsat = (int32_T)sec_c+(ta);
                if(secsat>32767)
                {
                    tc = 32767;
                }
                else if(secsat<-32768)
                {
                    tc = -32768;
                }
                else
                {
                    tc = secsat;
                }
                tsec = 5;
           }
           else                                                  //	sector 6
        	{   
                tb = (32767 + (sec_a+sec_c))>>1; 				//	t_1 = -sec_a, t_2 =-sec_c
        		tc = -sec_a+(tb);
                secsat = -((int32_T)sec_c)+(tc);
                if(secsat>32767)
                {
                    ta = 32767;
                }
                else if(secsat<-32768)
                {
                    ta = -32768;
                }
                else
                {
                    ta = secsat;
                }
                tsec = 6;
            }
        }
    else
        {
            if(sec_c>=0.0f)                                      //	sector 4
        	{
                ta = (32767 + (sec_a+sec_b))>>1;			//	t_1 = -sec_b, t_2 =-sec_a
        		tb = -sec_b+(ta);
        		secsat = -(int32_T)sec_a+(tb);
                if(secsat>32767)
                {
                    tc = 32767;
                }
                else if(secsat<-32768)
                {
                    tc = -32768;
                }
                else
                {
                    tc = secsat;
                }
                tsec = 4;
            }
        }
     }
if(ta<0)
{
    ta = 0;
}
if(tb<0)
{
    tb = 0;
}
if(tc<0)
{
    tc = 0;
}
a = ta;
b = tb;
c = tc;
sector = tsec;
