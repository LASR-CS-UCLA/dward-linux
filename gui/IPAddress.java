public class IPAddress{
        long Address;        

    public IPAddress()
    {
	Address = 0;
    }
    
    public IPAddress(long address)
    {
	Address = address;
    }
    
    /* Remember address as 32 bit number */
    public IPAddress(String sadd)
    {
	ParseIPAddress(sadd);
    }
    
    public void setAddress(long add)
    {
        Address = add;
    }
    
    /* Convert numeric address to a dotted notation */
    public String toString()
    {
        long q, r;
	String s;
        long na=Address;
        q=na/(int)Math.pow(256,3);
        r=na-q*(int)Math.pow(256,3);
        s=new String(q+".");        
        q=r/(int)Math.pow(256,2);
        r=r-q*(int)Math.pow(256,2);
        s=s+new String(q+".");
        q=r/256;
        r=r-q*256;
        s=s+new String(q+".");
	s=s+r;
	return s;
    }
    
    public long toLong()
    {
	return Address;
    }
    
    public void PrintIPAddress()
    {
        System.out.println(this.toString());     
    }

    /* Convert dottted representation to a 32 bit number
       and set address to that number */ 
    public String ParseIPAddress(String rest)
    {
        int rec_pos;
	String address = rest;
        String add1, add2, add3, add4;
	
        rec_pos = rest.indexOf(".");
        add1 = rest.substring(0,rec_pos);       
        rest = rest.substring(rec_pos+1);
        
        rec_pos = rest.indexOf(".");
        add2 = rest.substring(0,rec_pos);
        rest = rest.substring(rec_pos+1);
 
        rec_pos = rest.indexOf(".");
        add3 = rest.substring(0,rec_pos);
        rest = rest.substring(rec_pos+1);
 
        rec_pos = rest.indexOf("/");
	if (rec_pos!=-1)
	{
        	add4 = rest.substring(0,rec_pos);   
        	rest = rest.substring(rec_pos+1);
	}
	else
		add4 = rest;

        long na=(new Integer(add1)).intValue();
        na=na*256+(new Integer(add2)).intValue();
        na=na*256+(new Integer(add3)).intValue();
        na=na*256+(new Integer(add4)).intValue();
        setAddress(na);
        return rest;
    }
};










