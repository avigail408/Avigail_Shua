package com.example.democlalit.service;

import com.example.democlalit.entity.Custemer_based;
import com.example.democlalit.entity.Doctor;
import com.example.democlalit.repositories.CustomerRep;
import com.example.democlalit.repositories.DoctorRepo;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.util.List;

@Service
@RequiredArgsConstructor
public class AdminService {

    private final DoctorRepo doctorRepo;
    private final CustomerRep customerRep;

    public boolean login(String username, String password) {
        return "admin".equals(username) && "admin".equals(password);
    }

    public Custemer_based addCustomer(Custemer_based customer) {
        if (customer == null || customer.getCredentional() == null)
            throw new IllegalArgumentException("לקוח או פרטי התחברות חסרים");

        if (customerRep.existsByCredentional(customer.getCredentional()))
            throw new IllegalArgumentException("לקוח כבר קיים");

        return customerRep.save(customer);
    }

    public Custemer_based updateCustomer(int id, Custemer_based updatedCustomer) {
        Custemer_based existing = customerRep.findById(id)
                .orElseThrow(() -> new IllegalArgumentException("לקוח לא נמצא"));

        existing.setName(updatedCustomer.getName());
        existing.setDate(updatedCustomer.getDate());
        existing.setGender(updatedCustomer.getGender());
        existing.setCredentional(updatedCustomer.getCredentional());

        return customerRep.save(existing);
    }

    public boolean removeCustomer(int id) {
        if (customerRep.existsById(id)) {
            customerRep.deleteById(id);
            return true;
        }
        return false;
    }

    public List<Custemer_based> getAllCustomers() {
        return customerRep.findAll();
    }

    public Custemer_based getCustomerById(int id) {
        return customerRep.findById(id)
                .orElseThrow(() -> new IllegalArgumentException("לקוח לא נמצא"));
    }

    public List<Doctor> getAllDoctors() {
        return doctorRepo.findAll();
    }

    public Doctor getDoctorById(int id) {
        return doctorRepo.findById(id)
                .orElseThrow(() -> new IllegalArgumentException("רופא לא נמצא"));
    }

    public boolean removeDoctor(int id) {
        if (doctorRepo.existsById(id)) {
            doctorRepo.deleteById(id);
            return true;
        }
        return false;
    }
}